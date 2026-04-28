#pragma once

class IStorable {
public:
    virtual ~IStorable() = default;
    virtual bool save() = 0;
    virtual bool load() = 0;
};