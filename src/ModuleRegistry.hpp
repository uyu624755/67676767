#pragma once

#include "Module.hpp"

#include <memory>
#include <string_view>
#include <vector>

/// Global list of registered modules. Modules are added on mod load and stay
/// at stable addresses for the whole session.
class ModuleRegistry final {
public:
    static ModuleRegistry& get();

    Module* add(Module module);
    Module* get(std::string_view id) const;
    std::vector<Module*> all() const;

private:
    ModuleRegistry() = default;

    std::vector<std::unique_ptr<Module>> m_modules;
};
