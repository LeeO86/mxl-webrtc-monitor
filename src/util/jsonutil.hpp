#pragma once

#include "picojson/picojson.h"

#include <cstddef>
#include <map>
#include <string>

namespace mwm::json
{
// More than 64 open brackets. picojson calls itself for every one and has no limit: the stack would overflow.
inline bool tooDeep(std::string const& text)
{
    int depth = 0;
    bool quoted = false;
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        char const c = text[i];
        if (quoted)
        {
            if (c == '\\')
            {
                ++i;
            }
            else if (c == '"')
            {
                quoted = false;
            }
        }
        else if (c == '"')
        {
            quoted = true;
        }
        else if (c == '[' || c == '{')
        {
            if (++depth > 64)
            {
                return true;
            }
        }
        else if (c == ']' || c == '}')
        {
            --depth;
        }
    }
    return false;
}

inline picojson::value parse(std::string const& text, std::string* err)
{
    picojson::value value;
    std::string local;
    auto* target = err != nullptr ? err : &local;
    if (tooDeep(text))
    {
        *target = "JSON is nested too deeply";
        return value;
    }
    picojson::parse(value, text.begin(), text.end(), target);
    return value;
}

inline std::string escape(std::string const& text)
{
    return picojson::value(text).serialize();
}

inline std::string fieldString(picojson::value const& object, std::string const& key)
{
    if (!object.is<picojson::object>())
    {
        return {};
    }
    auto const& obj = object.get<picojson::object>();
    auto const it = obj.find(key);
    if (it == obj.end() || !it->second.is<std::string>())
    {
        return {};
    }
    return it->second.get<std::string>();
}
} // namespace mwm::json
