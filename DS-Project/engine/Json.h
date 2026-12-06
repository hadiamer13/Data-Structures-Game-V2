#pragma once

#include <string>

#include "../contracts/Containers.h"
#include "../contracts/Types.h"

namespace JsonType
{
    inline const int Null = 0;
    inline const int Bool = 1;
    inline const int Int = 2;
    inline const int String = 3;
    inline const int Array = 4;
    inline const int Object = 5;
}

class JsonValue
{
public:
    JsonValue();

    ~JsonValue();

    JsonValue(const JsonValue& other) = delete;

    JsonValue& operator=(const JsonValue& other) = delete;

    void setBool(bool value);

    void setInt(int value);

    void setString(const std::string& value);

    void setArray();

    void setObject();

    void addItem(JsonValue* value);

    void addMember(const std::string& key, JsonValue* value);

    int type() const;

    bool boolValue() const;

    int intValue() const;

    std::string stringValue() const;

    int arraySize() const;

    JsonValue* arrayAt(int index) const;

    int objectSize() const;

    std::string keyAt(int index) const;

    JsonValue* valueAt(int index) const;

    JsonValue* findKey(const std::string& key) const;

private:
    JsonValue* itemAt(int index) const;

    void growItems();

    int m_type;
    bool m_bool;
    int m_int;
    std::string m_string;
    JsonValue** m_items;
    int m_itemCount;
    int m_itemCapacity;
    StringArray m_keys;
};

class JsonParser
{
public:
    JsonParser();

    bool parse(const std::string& text, JsonValue** outRoot, int* outErrorPos);

    std::string lastError() const;

private:
    bool parseValue(int depth, JsonValue** out);

    bool parseObject(int depth, JsonValue** out);

    bool parseArray(int depth, JsonValue** out);

    bool parseString(std::string* out);

    bool parseNumber(JsonValue** out);

    bool parseLiteral(JsonValue** out);

    bool matchWord(const std::string& word);

    void skipWhitespace();

    bool atEnd() const;

    char peek() const;

    bool fail(int pos, const std::string& message);

    std::string m_text;
    int m_pos;
    std::string m_error;
    int m_errorPos;
};