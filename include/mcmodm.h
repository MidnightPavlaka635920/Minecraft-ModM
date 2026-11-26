#pragma once
#include <stdint.h>
#include <string>
#include <unordered_set>
#include <vector>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <format>
#include "color.h"
#include <utility>

#ifdef OPTIONAL
#undef OPTIONAL
#endif

using json = nlohmann::json;
enum class ProjectType{Mod, ModPack, ResourcePack, Shader, NONE};
struct search_result {
    std::string title;
    std::string author;
    std::string project_id;
};

struct areUpdatable{
    std::string name;
    std::string project_id;
    bool updatable;
};
struct list_info {
    std::string name;
    std::string project_id;
    std::string game_version;
};

struct ModInfo {
    std::string name;
    std::vector<std::string> authors;
    std::string description;
    std::string project_type;
    std::string project_id;
    bool ss = false;
    bool cs = false;
};
struct version_names_info {
    std::string ver_info;
    std::unordered_set<std::string> game_ver;
};
enum class InstallFlag : uint32_t {
    None        = 0,
    VerifyHash  = 1u << 0,
    AutoPathManagement = 1u << 1,
    JustInstall = 1u << 2,
    NoHandleDeps = 1u << 3,
    PushOGProject = 1u << 4,
};
enum class InstallWrapper : uint32_t {
    None        = 0,
    NoCheckInstalled  = 1u << 0,
    OptDeps = 1u << 1,
    Force = 1u << 2
};
enum class DependencyType {OPTIONAL, REQUIRED, INCOMPATIBLE, EMBEDDED, UNKNOWN};
struct Dependency{
    std::string name;
    std::string project_id;
    DependencyType dep_type;
};
constexpr InstallWrapper operator|(InstallWrapper a, InstallWrapper b)
{
    return static_cast<InstallWrapper>(
        static_cast<uint32_t>(a) |
        static_cast<uint32_t>(b)
    );
}
constexpr InstallWrapper operator&(InstallWrapper a, InstallWrapper b)
{
    return static_cast<InstallWrapper>(
        static_cast<uint32_t>(a) &
        static_cast<uint32_t>(b)
    );
}
constexpr InstallFlag operator|(InstallFlag a, InstallFlag b)
{
    return static_cast<InstallFlag>(
        static_cast<uint32_t>(a) |
        static_cast<uint32_t>(b)
    );
}

constexpr InstallFlag operator&(InstallFlag a, InstallFlag b)
{
    return static_cast<InstallFlag>(
        static_cast<uint32_t>(a) &
        static_cast<uint32_t>(b)
    );
}

namespace pb::McModm{

class McModm{
    private:
        std::string install_path;
    public:
        // Construct a manager bound to a specific installation path
        McModm(std::string path): install_path(path){};

        //search.h
        // Search for mods/plugins online by query (static)
        static std::vector<search_result> search_mods(const std::string& query);
        static std::vector<search_result> search_mods_cf(std::string& query);
        //packages.h
        // Load the installed packages information from disk
        json load_packages();
        // Save the installed packages information to disk
        void save_packages(const json& j);
        // Check if a package can be upgraded to a specific game version and loader
        static bool can_be_upgraded(const std::string& project_id, const std::string& game_version, const std::string& loader);
        // Check if a package is already installed
        bool is_installed(const std::string& project_id);
        // Mark a package as installed in the packages database
        void mark_installed(
            const std::string& project_id,
            const std::string& game_version,
            const std::string& loader,
            const std::string& file,
            const std::string& name,
            const std::string& type,
            const int& cf_type=0
        );
        // Resolve the package project type from its string identifier
        static ProjectType getProjectType(const std::string& type);
        ProjectType getProjectTypeCF(int type);
        // Get the installation directory for a project type
        static std::filesystem::path getInstallDirectory(ProjectType type);
        // Check whether a specific installed mod still exists on disk and matches the expected package metadata
        bool verify_mod(std::string project_id, json& packages,bool apm);
        //install.cpp
        // Install a mod/plugin by project ID and requirements
        void install_mod(const std::string& pn, const json& req, const std::string& versionString,InstallFlag& installFlag);
        std::vector<Dependency> get_deps(const std::string&project_id,const std::string&version_number,const json&req, const InstallFlag& installFlag, std::unordered_set<std::string>& visited);
        void install_wrapper(const std::vector<std::string>og_plan, const json& req, const std::string& versionString,InstallFlag& installFlag,const InstallWrapper& installWrapper = InstallWrapper::None);
        static std::string toLower(std::string str);
        static bool matchesLoader(
            const json& project,
            const json& file,
            const std::string& requestedLoader
        );
        //remove.cpp
        // Remove a package by project ID
        void remove_package(std::string package_id, bool just_remove, bool autoPathHandling);
        //updateall.cpp
        // Update all installed packages to a new game version and loaders
        void update_all_packages(std::string& version, std::vector<std::string>& loaders, json& req, std::vector<std::string> args);
        // Check if all packages are upgradeable to a specific version and loader
        std::vector<areUpdatable> check_all_upgradeable(std::string& version, std::string& loader);
        //list.cpp
        // List all installed packages
        std::vector<list_info> list_packs();
        //easy.cpp
        // Interactive easy install mode for mods/plugins
        void easy_install(bool color);
        // Interactive easy remove mode for mods/plugins
        void easy_remove(bool color);
        //iff.cpp
        // Install all packages from a packages.json file
        void  iff(const std::string& packages_path,InstallFlag& installFlag);
        //il.cpp
        // Install a local file as a mod/plugin
        void install_local(std::string& path_tif, std::string& name, std::string& version ,std::string& loader, std::string& type);
        //ck_vers.cpp
        // List all compatible versions for a project (static)
        static std::vector<std::string> list_compatible_versions(std::string project_id, const std::string& loader = "");
        // List loaders compatible with a specific project version
        static std::vector<std::string> list_comp_loaders(std::string& version, std::string& project_id);
        // List all known version numbers for a project, optionally filtered by game version
        static std::vector<version_names_info> list_version_nums(const std::string& project_id, const std::string& game_version);
        //info.cpp
        // Get detailed info for a project (static)
        static std::vector<ModInfo> mod_info(const std::string& query);
        // Print the current setup information for the configured installation path
        void getSetupInfo();
        //instances.cpp
        // Resolve a path or instance to an actual installation directory
        static std::string getPath(std::string& pathString, std::string& instanceString);
        // Get all saved named instances and their target directories
        static std::unordered_map<std::string, std::string> getInstances();
        // Save a named instance pointing to a target directory
        static void addInstance(std::string& path, std::string& name);
        // Remove a named instance by its identifier
        static void removeInstance(std::string& name);
        //verify_installed.cpp
        // Verify that all installed mods still exist on disk and prompt for missing-file recovery actions
        void verify_all_mods(json&req,InstallFlag&installFlag);
        //misc.cpp
        static std::string getConfigDir();
        template<typename... Args>
        std::string colored(const std::string& color,
                            std::format_string<Args...> fmt,
                            Args&&... args) {
            return color + std::format(fmt, std::forward<Args>(args)...)
                         + reset_color;
        }
        DependencyType get_dep_type_mr(std::string dep_type);
        DependencyType get_dep_type_cf(int type);
        std::string get_project_name(const std::string& project_id);
        std::string dep_type_to_str(DependencyType type);
        static void set_api_key(std::string key);
        static std::string get_api_key();
        static void remove_api_key();
    };
// Setup a managed installation directory with the given version and loader list
void setup(std::string& path, std::string& version, std::vector<std::string>& loaders);

}
