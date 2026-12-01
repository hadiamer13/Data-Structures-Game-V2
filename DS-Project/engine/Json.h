#pragma once

// Minimal JSON DOM and parser for level files.
// Supports objects, arrays, integers, strings, true, false and null.
// Rejects floats, unicode escapes, comments and trailing commas.
// Recursive descent is used here because parsing is not a stepping algorithm.
// Depth is limited to kMaxDepth nested levels.

#include <string>

#include "../contracts/Containers.h"
#include "../contracts/Types.h"

// Kinds of JSON values, stored in JsonValue::type().
namespace JsonType
{
    inline const int Null = 0;
    inline const int Bool = 1;
    inline const int Int = 2;
    inline const int String = 3;
    inline const int Array = 4;
    inline const int Object = 5;
}

// One JSON value. Owns its children: the destructor frees them.
class JsonValue
{
public:
    // Creates a null value.
    JsonValue();

    // Frees all child values owned by this value.
    ~JsonValue();

    // Copying is not allowed, so ownership is never duplicated.
    JsonValue(const JsonValue& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    JsonValue& operator=(const JsonValue& other) = delete;

    // Turns this value into a boolean with the given value.
    void setBool(bool value);

    // Turns this value into an integer with the given value.
    void setInt(int value);

    // Turns this value into a string with the given value.
    void setString(const std::string& value);

    // Turns this value into an empty array.
    void setArray();

    // Turns this value into an empty object.
    void setObject();

    // Appends a child to an array. Takes ownership of value.
    void addItem(JsonValue* value);

    // Appends a key and its value to an object. Takes ownership of value.
    void addMember(const std::string& key, JsonValue* value);

    // Returns the JsonType of this value.
    int type() const;

    // Returns the boolean, or false if this value is not a boolean.
    bool boolValue() const;

    // Returns the integer, or 0 if this value is not an integer.
    int intValue() const;

    // Returns the string, or an empty string if this value is not a string.
    std::string stringValue() const;

    // Returns the number of elements in an array, or 0 for other types.
    int arraySize() const;

    // Returns the array element at index, or nullptr if out of range.
    JsonValue* arrayAt(int index) const;

    // Returns the number of members in an object, or 0 for other types.
    int objectSize() const;

    // Returns the key of the member at index, or an empty string if out of range.
    std::string keyAt(int index) const;

    // Returns the value of the member at index, or nullptr if out of range.
    JsonValue* valueAt(int index) const;

    // Returns the value of the first member with this key, or nullptr if missing.
    JsonValue* findKey(const std::string& key) const;

private:
    // Returns the child at index, or nullptr if out of range.
    JsonValue* itemAt(int index) const;

    // Doubles the child buffer, or allocates the start capacity.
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

// Parses JSON text into a JsonValue tree.
class JsonParser
{
public:
    // Creates a parser with no error.
    JsonParser();

    // Parses text into *outRoot. On success *outErrorPos is kNull. On failure
    // *outRoot is nullptr and *outErrorPos is the byte index of the error.
    // The caller owns *outRoot and must delete it.
    bool parse(const std::string& text, JsonValue** outRoot, int* outErrorPos);

    // Returns a readable message for the last error, including the position.
    std::string lastError() const;

private:
    // Parses one value. depth is the current nesting level.
    bool parseValue(int depth, JsonValue** out);

    // Parses an object whose opening brace is at m_pos.
    bool parseObject(int depth, JsonValue** out);

    // Parses an array whose opening bracket is at m_pos.
    bool parseArray(int depth, JsonValue** out);

    // Parses a string whose opening quote is at m_pos.
    bool parseString(std::string* out);

    // Parses an integer, rejecting floats and out-of-range values.
    bool parseNumber(JsonValue** out);

    // Parses true, false or null.
    bool parseLiteral(JsonValue** out);

    // Advances m_pos past a matching word. Returns false if it does not match.
    bool matchWord(const std::string& word);

    // Skips spaces, tabs, newlines and carriage returns.
    void skipWhitespace();

    // Returns true when m_pos is past the end of the text.
    bool atEnd() const;

    // Returns the character at m_pos. Call only when atEnd() is false.
    char peek() const;

    // Records an error at pos and returns false.
    bool fail(int pos, const std::string& message);

    std::string m_text;
    int m_pos;
    std::string m_error;
    int m_errorPos;
};