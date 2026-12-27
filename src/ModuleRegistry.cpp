#include "ModuleRegistry.hpp"

ModuleRegistry& ModuleRegistry::get() {
    static ModuleRegistry instance;
    return instance;
}

Module* ModuleRegistry::add(Module module) {
    auto ptr = std::make_unique<Module>(std::move(module));
    auto raw = ptr.get();
    m_modules.push_back(std::move(ptr));
    return raw;
}

Module* ModuleRegistry::get(std::string_view id) const {
    for (auto const& mod : m_modules) {
        if (mod->id == id) return mod.get();
    }
    return nullptr;
}

std::vector<Module*> ModuleRegistry::all() const {
    std::vector<Module*> result;
    result.reserve(m_modules.size());
    for (auto const& mod : m_modules) {
        result.push_back(mod.get());
    }
    return result;
}
