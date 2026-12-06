#include "../engine/LevelLoader.h"

#include <fstream>
#include <sstream>

#include "../engine/Json.h"

namespace
{
    // Stores a message in *errorOut when the caller asks for it. Always returns false.
    bool setError(std::string* errorOut, const std::string& message)
    {
        if (errorOut != nullptr)
        {
            *errorOut = message;
        }
        return false;
    }

    // Reads a whole text file into *text. Returns false with an error if the file cannot be opened.
    bool readTextFile(const std::string& path, std::string* text, std::string* errorOut)
    {
        std::ifstream file(path.c_str());
        if (!file)
        {
            return setError(errorOut, "cannot open file '" + path + "'");
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        *text = buffer.str();
        return true;
    }

    // Reads an integer field. Fails with the field name if it is missing or not an integer.
    bool readInt(const JsonValue* obj, const std::string& key, int* out, std::string* errorOut)
    {
        JsonValue* value = obj->findKey(key);
        if (value == nullptr)
        {
            return setError(errorOut, "missing field '" + key + "'");
        }
        if (value->type() != JsonType::Int)
        {
            return setError(errorOut, "field '" + key + "' must be an integer");
        }
        *out = value->intValue();
        return true;
    }

    // Reads a string field. Fails with the field name if it is missing or not a string.
    bool readString(const JsonValue* obj, const std::string& key, std::string* out, std::string* errorOut)
    {
        JsonValue* value = obj->findKey(key);
        if (value == nullptr)
        {
            return setError(errorOut, "missing field '" + key + "'");
        }
        if (value->type() != JsonType::String)
        {
            return setError(errorOut, "field '" + key + "' must be a string");
        }
        *out = value->stringValue();
        return true;
    }

    // Reads a boolean field. Fails with the field name if it is missing or not a boolean.
    bool readBool(const JsonValue* obj, const std::string& key, bool* out, std::string* errorOut)
    {
        JsonValue* value = obj->findKey(key);
        if (value == nullptr)
        {
            return setError(errorOut, "missing field '" + key + "'");
        }
        if (value->type() != JsonType::Bool)
        {
            return setError(errorOut, "field '" + key + "' must be true or false");
        }
        *out = value->boolValue();
        return true;
    }

    // Reads an array field. Fails with the field name if it is missing or not an array.
    bool readArray(const JsonValue* obj, const std::string& key, const JsonValue** out, std::string* errorOut)
    {
        JsonValue* value = obj->findKey(key);
        if (value == nullptr)
        {
            return setError(errorOut, "missing field '" + key + "'");
        }
        if (value->type() != JsonType::Array)
        {
            return setError(errorOut, "field '" + key + "' must be an array");
        }
        *out = value;
        return true;
    }

    // Maps a kind name from the level file to a MissionKind value.
    bool mapKind(const std::string& name, int* out)
    {
        if (name == "representation")
        {
            *out = MissionKind::Representation;
            return true;
        }
        if (name == "selection")
        {
            *out = MissionKind::Selection;
            return true;
        }
        if (name == "route")
        {
            *out = MissionKind::Route;
            return true;
        }
        if (name == "order")
        {
            *out = MissionKind::Order;
            return true;
        }
        if (name == "assign")
        {
            *out = MissionKind::Assign;
            return true;
        }
        if (name == "flow")
        {
            *out = MissionKind::Flow;
            return true;
        }
        return false;
    }

    // Maps an algorithm name from the level file to an AlgoName value.
    bool mapAlgorithm(const std::string& name, int* out)
    {
        if (name == "traversal")
        {
            *out = AlgoName::Traversal;
            return true;
        }
        if (name == "dijkstra")
        {
            *out = AlgoName::Dijkstra;
            return true;
        }
        if (name == "bellman_ford")
        {
            *out = AlgoName::BellmanFord;
            return true;
        }
        if (name == "kruskal")
        {
            *out = AlgoName::Kruskal;
            return true;
        }
        if (name == "prim")
        {
            *out = AlgoName::Prim;
            return true;
        }
        if (name == "kahn")
        {
            *out = AlgoName::Kahn;
            return true;
        }
        if (name == "bipartite")
        {
            *out = AlgoName::Bipartite;
            return true;
        }
        if (name == "cut_vertices")
        {
            *out = AlgoName::CutVertices;
            return true;
        }
        if (name == "edmonds_karp")
        {
            *out = AlgoName::EdmondsKarp;
            return true;
        }
        return false;
    }

    // Maps a question type name from the level file to a QuestionType value.
    bool mapQuestionType(const std::string& name, int* out)
    {
        if (name == "degree")
        {
            *out = QuestionType::Degree;
            return true;
        }
        if (name == "edge_count")
        {
            *out = QuestionType::EdgeCount;
            return true;
        }
        if (name == "has_edge")
        {
            *out = QuestionType::HasEdge;
            return true;
        }
        return false;
    }

    // Reads the optional "questions" array. Vertex ids are checked against the built graph.
    bool readQuestions(const JsonValue* root, const Graph* graph, LevelData* level, std::string* errorOut)
    {
        level->questionCount = 0;
        JsonValue* list = root->findKey("questions");
        if (list == nullptr)
        {
            return true;
        }
        if (list->type() != JsonType::Array)
        {
            return setError(errorOut, "field 'questions' must be an array");
        }
        int count = list->arraySize();
        if (count > kMaxQuestions)
        {
            return setError(errorOut, "a level may hold at most " + std::to_string(kMaxQuestions) + " questions");
        }

        for (int i = 0; i < count; ++i)
        {
            const JsonValue* item = list->arrayAt(i);
            std::string where = "question " + std::to_string(i);
            if (item->type() != JsonType::Object)
            {
                return setError(errorOut, where + " must be an object");
            }

            QuestionData& question = level->questions[i];
            std::string typeName;
            if (!readString(item, "prompt", &question.prompt, errorOut))
            {
                return false;
            }
            if (!readString(item, "type", &typeName, errorOut))
            {
                return false;
            }
            if (!mapQuestionType(typeName, &question.type))
            {
                return setError(errorOut, where + " has unknown type '" + typeName + "'");
            }

            question.vertex = kNull;
            question.other = kNull;
            if (question.type != QuestionType::EdgeCount)
            {
                if (!readInt(item, "vertex", &question.vertex, errorOut))
                {
                    return false;
                }
                if (graph->vertexAt(question.vertex) == nullptr)
                {
                    return setError(errorOut, where + " has an invalid 'vertex' id");
                }
            }
            if (question.type == QuestionType::HasEdge)
            {
                if (!readInt(item, "other", &question.other, errorOut))
                {
                    return false;
                }
                if (graph->vertexAt(question.other) == nullptr)
                {
                    return setError(errorOut, where + " has an invalid 'other' id");
                }
            }
            level->questionCount = i + 1;
        }
        return true;
    }

    // Builds the graph from the vertex and edge arrays. Checks ids, order and ranges.
    bool buildGraph(const JsonValue* verticesJson, const JsonValue* edgesJson, bool directed,
        Graph* graph, std::string* errorOut)
    {
        int vertexCount = verticesJson->arraySize();
        int edgeCount = edgesJson->arraySize();
        graph->init(vertexCount, directed);

        for (int i = 0; i < vertexCount; ++i)
        {
            const JsonValue* item = verticesJson->arrayAt(i);
            std::string where = "vertex " + std::to_string(i);
            if (item->type() != JsonType::Object)
            {
                return setError(errorOut, where + " must be an object");
            }

            int id = kNull;
            if (!readInt(item, "id", &id, errorOut))
            {
                return false;
            }
            if (id != i)
            {
                return setError(errorOut, "vertex ids must be 0 to n-1 in order; expected " +
                    std::to_string(i) + " but found " + std::to_string(id));
            }

            std::string label;
            int x = 0;
            int y = 0;
            if (!readString(item, "label", &label, errorOut))
            {
                return false;
            }
            if (!readInt(item, "x", &x, errorOut))
            {
                return false;
            }
            if (!readInt(item, "y", &y, errorOut))
            {
                return false;
            }
            graph->addVertex(label, x, y);
        }

        for (int i = 0; i < edgeCount; ++i)
        {
            const JsonValue* item = edgesJson->arrayAt(i);
            std::string where = "edge " + std::to_string(i);
            if (item->type() != JsonType::Object)
            {
                return setError(errorOut, where + " must be an object");
            }

            int id = kNull;
            if (!readInt(item, "id", &id, errorOut))
            {
                return false;
            }
            if (id != i)
            {
                return setError(errorOut, "edge ids must be 0 to m-1 in order; expected " +
                    std::to_string(i) + " but found " + std::to_string(id));
            }

            int from = kNull;
            int to = kNull;
            int weight = 0;
            if (!readInt(item, "from", &from, errorOut))
            {
                return false;
            }
            if (!readInt(item, "to", &to, errorOut))
            {
                return false;
            }
            if (!readInt(item, "weight", &weight, errorOut))
            {
                return false;
            }

            int capacity = 0;
            JsonValue* capacityValue = item->findKey("capacity");
            if (capacityValue != nullptr)
            {
                if (capacityValue->type() != JsonType::Int)
                {
                    return setError(errorOut, where + " field 'capacity' must be an integer");
                }
                capacity = capacityValue->intValue();
            }

            if (from < 0 || from >= vertexCount)
            {
                return setError(errorOut, where + " has invalid 'from' vertex id " + std::to_string(from));
            }
            if (to < 0 || to >= vertexCount)
            {
                return setError(errorOut, where + " has invalid 'to' vertex id " + std::to_string(to));
            }

            graph->addEdge(from, to, weight, capacity);
        }
        return true;
    }

    // Reads all level fields from one level object and builds its graph. Fills out on success.
    bool fillLevel(const JsonValue* root, LevelData* out, std::string* errorOut)
    {
        if (root->type() != JsonType::Object)
        {
            return setError(errorOut, "level must be a JSON object");
        }

        std::string kindName;
        std::string algorithmName;
        LevelData level;
        level.graph = nullptr;
        level.mistakeBudget = kDefaultMistakeBudget;
        level.questionCount = 0;

        if (!readString(root, "id", &level.id, errorOut))
        {
            return false;
        }
        if (!readString(root, "title", &level.title, errorOut))
        {
            return false;
        }
        if (!readString(root, "kind", &kindName, errorOut))
        {
            return false;
        }
        if (!mapKind(kindName, &level.kind))
        {
            return setError(errorOut, "unknown kind '" + kindName + "'");
        }
        if (!readString(root, "algorithm", &algorithmName, errorOut))
        {
            return false;
        }
        if (!mapAlgorithm(algorithmName, &level.algorithm))
        {
            return setError(errorOut, "unknown algorithm '" + algorithmName + "'");
        }
        if (!readBool(root, "directed", &level.directed, errorOut))
        {
            return false;
        }
        if (!readInt(root, "source", &level.source, errorOut))
        {
            return false;
        }
        if (!readInt(root, "target", &level.target, errorOut))
        {
            return false;
        }
        if (!readInt(root, "mistakePenalty", &level.mistakePenalty, errorOut))
        {
            return false;
        }
        if (!readInt(root, "expectedCost", &level.expectedCost, errorOut))
        {
            return false;
        }

        const JsonValue* verticesJson = nullptr;
        const JsonValue* edgesJson = nullptr;
        if (!readArray(root, "vertices", &verticesJson, errorOut))
        {
            return false;
        }
        if (!readArray(root, "edges", &edgesJson, errorOut))
        {
            return false;
        }

        Graph* graph = new Graph();
        if (!buildGraph(verticesJson, edgesJson, level.directed, graph, errorOut))
        {
            delete graph;
            return false;
        }

        if (level.source < 0 || level.source >= graph->vertexCount())
        {
            delete graph;
            return setError(errorOut, "'source' is not a valid vertex id");
        }
        if (level.target < 0 || level.target >= graph->vertexCount())
        {
            delete graph;
            return setError(errorOut, "'target' is not a valid vertex id");
        }

        JsonValue* budgetValue = root->findKey("mistakeBudget");
        if (budgetValue != nullptr)
        {
            if (budgetValue->type() != JsonType::Int || budgetValue->intValue() < 1)
            {
                delete graph;
                return setError(errorOut, "field 'mistakeBudget' must be a positive integer");
            }
            level.mistakeBudget = budgetValue->intValue();
        }

        if (!readQuestions(root, graph, &level, errorOut))
        {
            delete graph;
            return false;
        }

        level.graph = graph;
        *out = level;
        return true;
    }
}

bool LevelLoader::loadFromText(const std::string& jsonText, LevelData* out, std::string* errorOut)
{
    out->graph = nullptr;

    JsonParser parser;
    JsonValue* root = nullptr;
    int errorPos = kNull;
    if (!parser.parse(jsonText, &root, &errorPos))
    {
        return setError(errorOut, parser.lastError());
    }

    bool ok = fillLevel(root, out, errorOut);
    delete root;
    return ok;
}

bool LevelLoader::loadFromFile(const std::string& path, LevelData* out, std::string* errorOut)
{
    out->graph = nullptr;
    std::string text;
    if (!readTextFile(path, &text, errorOut))
    {
        return false;
    }
    return loadFromText(text, out, errorOut);
}

bool LevelLoader::loadArrayFromText(const std::string& jsonText, LevelData** outLevels, int* outCount,
    std::string* errorOut)
{
    *outLevels = nullptr;
    *outCount = 0;

    JsonParser parser;
    JsonValue* root = nullptr;
    int errorPos = kNull;
    if (!parser.parse(jsonText, &root, &errorPos))
    {
        return setError(errorOut, parser.lastError());
    }
    if (root->type() != JsonType::Array)
    {
        delete root;
        return setError(errorOut, "level file must be a JSON array of level objects");
    }

    int count = root->arraySize();
    LevelData* levels = new LevelData[count]();
    for (int i = 0; i < count; ++i)
    {
        levels[i].graph = nullptr;
        if (!fillLevel(root->arrayAt(i), &levels[i], errorOut))
        {
            freeLevelArray(levels, count);
            delete root;
            return false;
        }
    }

    delete root;
    *outLevels = levels;
    *outCount = count;
    return true;
}

bool LevelLoader::loadArrayFromFile(const std::string& path, LevelData** outLevels, int* outCount,
    std::string* errorOut)
{
    *outLevels = nullptr;
    *outCount = 0;
    std::string text;
    if (!readTextFile(path, &text, errorOut))
    {
        return false;
    }
    return loadArrayFromText(text, outLevels, outCount, errorOut);
}

void LevelLoader::freeLevel(LevelData* level)
{
    if (level == nullptr)
    {
        return;
    }
    delete level->graph;
    level->graph = nullptr;
}

void LevelLoader::freeLevelArray(LevelData* levels, int count)
{
    if (levels == nullptr)
    {
        return;
    }
    for (int i = 0; i < count; ++i)
    {
        freeLevel(&levels[i]);
    }
    delete[] levels;
}