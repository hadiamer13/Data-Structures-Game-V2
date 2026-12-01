#include "Json.h"

// Start capacity of a child buffer. Grows by doubling.
inline const int kJsonStartCapacity = 4;

// Maximum nesting depth of arrays and objects.
inline const int kMaxDepth = 64;

// Largest magnitude accepted for an int (2147483647).
inline const long long kIntMax = 2147483647LL;

namespace
{
    // Returns true for the characters '0' to '9'.
    bool isDigitChar(char c)
    {
        return c >= '0' && c <= '9';
    }
}

// ---------------------------------------------------------------- JsonValue

JsonValue::JsonValue()
{
    m_type = JsonType::Null;
    m_bool = false;
    m_int = 0;
    m_items = nullptr;
    m_itemCount = 0;
    m_itemCapacity = 0;
}

JsonValue::~JsonValue()
{
    for (int i = 0; i < m_itemCount; ++i)
    {
        delete m_items[i];
    }
    delete[] m_items;
}

void JsonValue::setBool(bool value)
{
    m_type = JsonType::Bool;
    m_bool = value;
}

void JsonValue::setInt(int value)
{
    m_type = JsonType::Int;
    m_int = value;
}

void JsonValue::setString(const std::string& value)
{
    m_type = JsonType::String;
    m_string = value;
}

void JsonValue::setArray()
{
    m_type = JsonType::Array;
}

void JsonValue::setObject()
{
    m_type = JsonType::Object;
}

void JsonValue::addItem(JsonValue* value)
{
    if (m_itemCount == m_itemCapacity)
    {
        growItems();
    }
    m_items[m_itemCount] = value;
    ++m_itemCount;
}

void JsonValue::addMember(const std::string& key, JsonValue* value)
{
    m_keys.push(key);
    addItem(value);
}

int JsonValue::type() const
{
    return m_type;
}

bool JsonValue::boolValue() const
{
    if (m_type != JsonType::Bool)
    {
        return false;
    }
    return m_bool;
}

int JsonValue::intValue() const
{
    if (m_type != JsonType::Int)
    {
        return 0;
    }
    return m_int;
}

std::string JsonValue::stringValue() const
{
    if (m_type != JsonType::String)
    {
        return std::string();
    }
    return m_string;
}

int JsonValue::arraySize() const
{
    if (m_type != JsonType::Array)
    {
        return 0;
    }
    return m_itemCount;
}

JsonValue* JsonValue::arrayAt(int index) const
{
    if (m_type != JsonType::Array)
    {
        return nullptr;
    }
    return itemAt(index);
}

int JsonValue::objectSize() const
{
    if (m_type != JsonType::Object)
    {
        return 0;
    }
    return m_itemCount;
}

std::string JsonValue::keyAt(int index) const
{
    if (m_type != JsonType::Object)
    {
        return std::string();
    }
    return m_keys.get(index);
}

JsonValue* JsonValue::valueAt(int index) const
{
    if (m_type != JsonType::Object)
    {
        return nullptr;
    }
    return itemAt(index);
}

JsonValue* JsonValue::findKey(const std::string& key) const
{
    if (m_type != JsonType::Object)
    {
        return nullptr;
    }
    for (int i = 0; i < m_itemCount; ++i)
    {
        if (m_keys.get(i) == key)
        {
            return m_items[i];
        }
    }
    return nullptr;
}

JsonValue* JsonValue::itemAt(int index) const
{
    if (index < 0 || index >= m_itemCount)
    {
        return nullptr;
    }
    return m_items[index];
}

void JsonValue::growItems()
{
    int newCapacity = kJsonStartCapacity;
    if (m_itemCapacity > 0)
    {
        newCapacity = m_itemCapacity * 2;
    }
    JsonValue** newItems = new JsonValue * [newCapacity];
    for (int i = 0; i < m_itemCount; ++i)
    {
        newItems[i] = m_items[i];
    }
    delete[] m_items;
    m_items = newItems;
    m_itemCapacity = newCapacity;
}

// ---------------------------------------------------------------- JsonParser

JsonParser::JsonParser()
{
    m_pos = 0;
    m_errorPos = kNull;
}

bool JsonParser::parse(const std::string& text, JsonValue** outRoot, int* outErrorPos)
{
    m_text = text;
    m_pos = 0;
    m_error = std::string();
    m_errorPos = kNull;
    *outRoot = nullptr;

    JsonValue* root = nullptr;
    if (!parseValue(0, &root))
    {
        *outErrorPos = m_errorPos;
        return false;
    }

    skipWhitespace();
    if (!atEnd())
    {
        std::string message = "unexpected character '";
        message.push_back(peek());
        message += "'";
        fail(m_pos, message);
        delete root;
        *outErrorPos = m_errorPos;
        return false;
    }

    *outRoot = root;
    *outErrorPos = kNull;
    return true;
}

std::string JsonParser::lastError() const
{
    return m_error;
}

bool JsonParser::parseValue(int depth, JsonValue** out)
{
    *out = nullptr;
    skipWhitespace();
    if (atEnd())
    {
        return fail(m_pos, "unexpected end of input");
    }

    char c = peek();
    if (c == '{')
    {
        return parseObject(depth + 1, out);
    }
    if (c == '[')
    {
        return parseArray(depth + 1, out);
    }
    if (c == '"')
    {
        std::string text;
        if (!parseString(&text))
        {
            return false;
        }
        JsonValue* value = new JsonValue();
        value->setString(text);
        *out = value;
        return true;
    }
    if (c == '-' || isDigitChar(c))
    {
        return parseNumber(out);
    }
    if (c == 't' || c == 'f' || c == 'n')
    {
        return parseLiteral(out);
    }

    std::string message = "unexpected character '";
    message.push_back(c);
    message += "'";
    return fail(m_pos, message);
}

bool JsonParser::parseObject(int depth, JsonValue** out)
{
    if (depth > kMaxDepth)
    {
        return fail(m_pos, "nesting too deep");
    }
    ++m_pos;

    JsonValue* object = new JsonValue();
    object->setObject();

    skipWhitespace();
    if (!atEnd() && peek() == '}')
    {
        ++m_pos;
        *out = object;
        return true;
    }

    while (true)
    {
        skipWhitespace();
        if (atEnd())
        {
            delete object;
            return fail(m_pos, "unexpected end of input");
        }
        if (peek() != '"')
        {
            delete object;
            return fail(m_pos, "expected string key");
        }

        std::string key;
        if (!parseString(&key))
        {
            delete object;
            return false;
        }

        skipWhitespace();
        if (atEnd() || peek() != ':')
        {
            delete object;
            return fail(m_pos, "expected ':'");
        }
        ++m_pos;

        JsonValue* value = nullptr;
        if (!parseValue(depth, &value))
        {
            delete object;
            return false;
        }
        object->addMember(key, value);

        skipWhitespace();
        if (atEnd())
        {
            delete object;
            return fail(m_pos, "unexpected end of input, expected ',' or '}'");
        }
        if (peek() == ',')
        {
            ++m_pos;
            skipWhitespace();
            if (!atEnd() && peek() == '}')
            {
                delete object;
                return fail(m_pos, "trailing comma");
            }
            continue;
        }
        if (peek() == '}')
        {
            ++m_pos;
            *out = object;
            return true;
        }
        delete object;
        return fail(m_pos, "expected ',' or '}'");
    }
}

bool JsonParser::parseArray(int depth, JsonValue** out)
{
    if (depth > kMaxDepth)
    {
        return fail(m_pos, "nesting too deep");
    }
    ++m_pos;

    JsonValue* array = new JsonValue();
    array->setArray();

    skipWhitespace();
    if (!atEnd() && peek() == ']')
    {
        ++m_pos;
        *out = array;
        return true;
    }

    while (true)
    {
        JsonValue* item = nullptr;
        if (!parseValue(depth, &item))
        {
            delete array;
            return false;
        }
        array->addItem(item);

        skipWhitespace();
        if (atEnd())
        {
            delete array;
            return fail(m_pos, "unexpected end of input, expected ',' or ']'");
        }
        if (peek() == ',')
        {
            ++m_pos;
            skipWhitespace();
            if (!atEnd() && peek() == ']')
            {
                delete array;
                return fail(m_pos, "trailing comma");
            }
            continue;
        }
        if (peek() == ']')
        {
            ++m_pos;
            *out = array;
            return true;
        }
        delete array;
        return fail(m_pos, "expected ',' or ']'");
    }
}

bool JsonParser::parseString(std::string* out)
{
    int start = m_pos;
    ++m_pos;
    out->clear();

    while (true)
    {
        if (atEnd())
        {
            return fail(start, "unterminated string");
        }

        char c = peek();
        if (c == '"')
        {
            ++m_pos;
            return true;
        }

        if (c == '\\')
        {
            int escapePos = m_pos;
            ++m_pos;
            if (atEnd())
            {
                return fail(start, "unterminated string");
            }
            char e = peek();
            if (e == 'u')
            {
                return fail(escapePos, "unicode escapes are not supported");
            }
            if (e == '"')
            {
                out->push_back('"');
            }
            else if (e == '\\')
            {
                out->push_back('\\');
            }
            else if (e == 'n')
            {
                out->push_back('\n');
            }
            else if (e == 't')
            {
                out->push_back('\t');
            }
            else
            {
                std::string message = "invalid escape '\\";
                message.push_back(e);
                message += "'";
                return fail(escapePos, message);
            }
            ++m_pos;
            continue;
        }

        out->push_back(c);
        ++m_pos;
    }
}

bool JsonParser::parseNumber(JsonValue** out)
{
    int start = m_pos;
    bool negative = false;
    if (peek() == '-')
    {
        negative = true;
        ++m_pos;
    }

    if (atEnd() || !isDigitChar(peek()))
    {
        return fail(m_pos, "expected digit");
    }

    long long value = 0;
    while (!atEnd() && isDigitChar(peek()))
    {
        value = value * 10 + (peek() - '0');
        if (value > kIntMax + 1)
        {
            return fail(start, "integer out of range");
        }
        ++m_pos;
    }

    if (!atEnd() && (peek() == '.' || peek() == 'e' || peek() == 'E'))
    {
        return fail(m_pos, "floats are not supported");
    }

    if (!negative && value > kIntMax)
    {
        return fail(start, "integer out of range");
    }
    if (negative && value > kIntMax + 1)
    {
        return fail(start, "integer out of range");
    }

    long long signedValue = value;
    if (negative)
    {
        signedValue = -value;
    }

    JsonValue* number = new JsonValue();
    number->setInt(static_cast<int>(signedValue));
    *out = number;
    return true;
}

bool JsonParser::parseLiteral(JsonValue** out)
{
    JsonValue* value = new JsonValue();
    if (matchWord("true"))
    {
        value->setBool(true);
    }
    else if (matchWord("false"))
    {
        value->setBool(false);
    }
    else if (matchWord("null"))
    {
        // A new JsonValue is already null, so nothing else to set.
    }
    else
    {
        delete value;
        return fail(m_pos, "invalid literal");
    }
    *out = value;
    return true;
}

bool JsonParser::matchWord(const std::string& word)
{
    int length = static_cast<int>(word.size());
    if (m_pos + length > static_cast<int>(m_text.size()))
    {
        return false;
    }
    if (m_text.compare(m_pos, word.size(), word) != 0)
    {
        return false;
    }
    m_pos += length;
    return true;
}

void JsonParser::skipWhitespace()
{
    while (!atEnd())
    {
        char c = peek();
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
        {
            return;
        }
        ++m_pos;
    }
}

bool JsonParser::atEnd() const
{
    return m_pos >= static_cast<int>(m_text.size());
}

char JsonParser::peek() const
{
    return m_text[m_pos];
}

bool JsonParser::fail(int pos, const std::string& message)
{
    m_errorPos = pos;
    m_error = message + " at position " + std::to_string(pos);
    return false;
}