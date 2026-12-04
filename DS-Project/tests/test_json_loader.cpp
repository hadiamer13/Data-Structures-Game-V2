#include "..\third_party\doctest\doctest.h"

#include <string>

#include "../contracts/Types.h"
#include "../engine/Json.h"
#include "../engine/LevelLoader.h"

namespace
{
    // Three vertices in order, as a JSON array.
    std::string threeVertices()
    {
        return "[{\"id\":0,\"label\":\"A\",\"x\":0,\"y\":0},"
            "{\"id\":1,\"label\":\"B\",\"x\":1,\"y\":0},"
            "{\"id\":2,\"label\":\"C\",\"x\":2,\"y\":0}]";
    }

    // Two edges, one with an explicit capacity and one with the default.
    std::string twoEdges()
    {
        return "[{\"id\":0,\"from\":0,\"to\":1,\"weight\":4},"
            "{\"id\":1,\"from\":1,\"to\":2,\"weight\":-2,\"capacity\":5}]";
    }

    // Builds a complete level text. kindField and algorithmField include their trailing comma,
    // or are empty, so tests can leave a field out.
    std::string makeLevel(const std::string& kindField, const std::string& algorithmField,
        const std::string& vertices, const std::string& edges)
    {
        return "{\"id\":\"1.1\",\"title\":\"Test\"," + kindField + algorithmField +
            "\"directed\":true,\"source\":0,\"target\":2,\"mistakePenalty\":1,"
            "\"expectedCost\":6,\"vertices\":" + vertices + ",\"edges\":" + edges + "}";
    }
}

// ---------------------------------------------------------------- JSON parser

TEST_CASE("Json: empty object parses to an object with no members")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse("{}", &root, &errPos) == true);
    REQUIRE(root != nullptr);
    CHECK(root->type() == JsonType::Object);
    CHECK(root->objectSize() == 0);
    CHECK(errPos == kNull);
    delete root;
}

TEST_CASE("Json: array [1,2,3] keeps order and size")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse("[1,2,3]", &root, &errPos) == true);
    REQUIRE(root != nullptr);
    CHECK(root->type() == JsonType::Array);
    REQUIRE(root->arraySize() == 3);
    CHECK(root->arrayAt(0)->intValue() == 1);
    CHECK(root->arrayAt(1)->intValue() == 2);
    CHECK(root->arrayAt(2)->intValue() == 3);
    CHECK(root->arrayAt(3) == nullptr);
    CHECK(root->arrayAt(-1) == nullptr);
    delete root;
}

TEST_CASE("Json: nested object with string, int, bool, null and object values")
{
    std::string text = "{\"name\":\"Vault\",\"count\":3,\"open\":true,\"note\":null,\"inner\":{\"x\":-7}}";
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse(text, &root, &errPos) == true);
    REQUIRE(root != nullptr);
    CHECK(root->objectSize() == 5);

    JsonValue* name = root->findKey("name");
    REQUIRE(name != nullptr);
    CHECK(name->type() == JsonType::String);
    CHECK(name->stringValue() == "Vault");

    JsonValue* count = root->findKey("count");
    REQUIRE(count != nullptr);
    CHECK(count->type() == JsonType::Int);
    CHECK(count->intValue() == 3);

    JsonValue* open = root->findKey("open");
    REQUIRE(open != nullptr);
    CHECK(open->type() == JsonType::Bool);
    CHECK(open->boolValue() == true);

    JsonValue* note = root->findKey("note");
    REQUIRE(note != nullptr);
    CHECK(note->type() == JsonType::Null);

    JsonValue* inner = root->findKey("inner");
    REQUIRE(inner != nullptr);
    CHECK(inner->type() == JsonType::Object);
    REQUIRE(inner->findKey("x") != nullptr);
    CHECK(inner->findKey("x")->intValue() == -7);

    delete root;
}

TEST_CASE("Json: negative integer -7 parses to -7")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse("[-7]", &root, &errPos) == true);
    REQUIRE(root != nullptr);
    REQUIRE(root->arrayAt(0) != nullptr);
    CHECK(root->arrayAt(0)->intValue() == -7);
    delete root;
}

TEST_CASE("Json: missing colon fails with the correct position and message")
{
    // Text: {"a" 1}   The colon should be at index 4 and the error at index 5.
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    CHECK(parser.parse("{\"a\" 1}", &root, &errPos) == false);
    CHECK(root == nullptr);
    CHECK(errPos == 5);
    CHECK(parser.lastError() == "expected ':' at position 5");
}

TEST_CASE("Json: float 1.5 is rejected at the decimal point")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    CHECK(parser.parse("[1.5]", &root, &errPos) == false);
    CHECK(root == nullptr);
    CHECK(errPos == 2);
}

TEST_CASE("Json: unicode escape \\u0041 is rejected")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    CHECK(parser.parse("[\"\\u0041\"]", &root, &errPos) == false);
    CHECK(root == nullptr);
    CHECK(errPos == 2);
}

TEST_CASE("Json: trailing comma [1,2,] is rejected")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    CHECK(parser.parse("[1,2,]", &root, &errPos) == false);
    CHECK(root == nullptr);
    CHECK(errPos == 5);
}

TEST_CASE("Json: text after the root value is rejected")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    CHECK(parser.parse("{} x", &root, &errPos) == false);
    CHECK(root == nullptr);
    CHECK(errPos == 3);
}

TEST_CASE("Json: findKey returns the first match for a duplicate key")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse("{\"a\":1,\"a\":2,\"b\":3}", &root, &errPos) == true);
    REQUIRE(root != nullptr);
    REQUIRE(root->findKey("a") != nullptr);
    CHECK(root->findKey("a")->intValue() == 1);
    REQUIRE(root->findKey("b") != nullptr);
    CHECK(root->findKey("b")->intValue() == 3);
    delete root;
}

TEST_CASE("Json: findKey returns nullptr for a missing key")
{
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse("{\"a\":1}", &root, &errPos) == true);
    REQUIRE(root != nullptr);
    CHECK(root->findKey("missing") == nullptr);
    CHECK(root->keyAt(0) == "a");
    CHECK(root->keyAt(5) == std::string());
    CHECK(root->valueAt(0)->intValue() == 1);
    CHECK(root->valueAt(1) == nullptr);
    delete root;
}

TEST_CASE("Json: string escapes \\\" \\\\ \\n \\t are decoded")
{
    std::string text = "[\"a\\\"b\\\\c\\nd\\te\"]";
    JsonParser parser;
    JsonValue* root = nullptr;
    int errPos = kNull;
    REQUIRE(parser.parse(text, &root, &errPos) == true);
    REQUIRE(root != nullptr);
    CHECK(root->arrayAt(0)->stringValue() == std::string("a\"b\\c\nd\te"));
    delete root;
}

// ---------------------------------------------------------------- Level loader

TEST_CASE("LevelLoader: a valid level loads with the correct counts and fields")
{
    LevelLoader loader;
    LevelData level;
    std::string err;
    std::string text = makeLevel("\"kind\":\"route\",", "\"algorithm\":\"bellman_ford\",",
        threeVertices(), twoEdges());
    REQUIRE(loader.loadFromText(text, &level, &err) == true);
    REQUIRE(level.graph != nullptr);
    CHECK(err.empty());

    CHECK(level.id == "1.1");
    CHECK(level.kind == MissionKind::Route);
    CHECK(level.algorithm == AlgoName::BellmanFord);
    CHECK(level.directed == true);
    CHECK(level.source == 0);
    CHECK(level.target == 2);
    CHECK(level.expectedCost == 6);

    CHECK(level.graph->vertexCount() == 3);
    CHECK(level.graph->edgeCount() == 2);
    REQUIRE(level.graph->edgeAt(1) != nullptr);
    CHECK(level.graph->edgeAt(1)->weight == -2);
    CHECK(level.graph->edgeAt(1)->capacity == 5);
    CHECK(level.graph->edgeAt(0)->capacity == 0);

    loader.freeLevel(&level);
    CHECK(level.graph == nullptr);
}

TEST_CASE("LevelLoader: missing field 'algorithm' fails and names the field")
{
    LevelLoader loader;
    LevelData level;
    std::string err;
    std::string text = makeLevel("\"kind\":\"route\",", "", threeVertices(), twoEdges());
    CHECK(loader.loadFromText(text, &level, &err) == false);
    CHECK(level.graph == nullptr);
    CHECK(err.find("algorithm") != std::string::npos);
}

TEST_CASE("LevelLoader: unknown kind 'foo' fails")
{
    LevelLoader loader;
    LevelData level;
    std::string err;
    std::string text = makeLevel("\"kind\":\"foo\",", "\"algorithm\":\"dijkstra\",",
        threeVertices(), twoEdges());
    CHECK(loader.loadFromText(text, &level, &err) == false);
    CHECK(level.graph == nullptr);
    CHECK(err.find("foo") != std::string::npos);
}

TEST_CASE("LevelLoader: edge with a 'to' id out of range fails")
{
    LevelLoader loader;
    LevelData level;
    std::string err;
    std::string edges = "[{\"id\":0,\"from\":0,\"to\":9,\"weight\":1}]";
    std::string text = makeLevel("\"kind\":\"route\",", "\"algorithm\":\"dijkstra\",",
        threeVertices(), edges);
    CHECK(loader.loadFromText(text, &level, &err) == false);
    CHECK(level.graph == nullptr);
    CHECK(err.find("'to'") != std::string::npos);
}

TEST_CASE("LevelLoader: vertex ids not in order fail")
{
    LevelLoader loader;
    LevelData level;
    std::string err;
    std::string vertices = "[{\"id\":0,\"label\":\"A\",\"x\":0,\"y\":0},"
        "{\"id\":2,\"label\":\"B\",\"x\":1,\"y\":0},"
        "{\"id\":1,\"label\":\"C\",\"x\":2,\"y\":0}]";
    std::string text = makeLevel("\"kind\":\"route\",", "\"algorithm\":\"dijkstra\",",
        vertices, twoEdges());
    CHECK(loader.loadFromText(text, &level, &err) == false);
    CHECK(level.graph == nullptr);
    CHECK(err.find("vertex ids") != std::string::npos);
}

TEST_CASE("LevelLoader: freeLevel releases the graph and is safe to call twice")
{
    LevelLoader loader;
    LevelData level;
    std::string err;
    std::string text = makeLevel("\"kind\":\"flow\",", "\"algorithm\":\"edmonds_karp\",",
        threeVertices(), twoEdges());
    REQUIRE(loader.loadFromText(text, &level, &err) == true);
    REQUIRE(level.graph != nullptr);
    loader.freeLevel(&level);
    CHECK(level.graph == nullptr);
    loader.freeLevel(&level);
    CHECK(level.graph == nullptr);
}