#pragma once
#include "gow1/assets/asset_handle.h"
#include "gow1/render/shared_count.h"
#include "sdk/libc/ps3std/string.h"
#include "sdk/libc/ps3std/tree.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::assets {

struct HandleSet;

struct AssetFactory {
    be<u32> _00;                       // 0x00
    bfn<void()> fn;                    // 0x04
    render::SharedPtr<void> owner;     // 0x08

    AssetFactory() = default;
    AssetFactory(const AssetFactory& o) : _00(o._00), fn(o.fn), owner(o.owner) {
        if (owner.pn) render::shared_add_ref(owner.pn.get());
    }
};
GOWC_SIZE(AssetFactory, 0x10);

struct FactoryEntry {
    be<u32> type;
    AssetFactory factory;
};
struct FactoryKey {
    u32 operator()(const FactoryEntry& e) const { return e.type; }
};

struct RawList {
    u8 alloc_pad[4];
    bep<void> head;
    be<u32> size;
};
struct RawTree {
    u8 alloc_pad[4];
    bep<void> head;
    be<u32> size;
};
void raw_tree_construct(RawTree* t, u32 node_size, u32 color_offset);

struct AssetManager;
struct AssetManagerVt {
    void (*dtor)(AssetManager* self);      // 0x00
    void (*destroy)(AssetManager* self);   // 0x04
    void (*slot_08)();                     // 0x08
    void (*slot_0c)();                     // 0x0c
    void (*slot_10)();                     // 0x10
    void (*slot_14)();                     // 0x14
};

using FactoryMap = ps3std::Tree<FactoryEntry, FactoryKey>;

struct AssetManager {
    bep<const AssetManagerVt> vt;                           // 0x00
    FactoryMap factories;                                   // 0x04
    RawList pending;                                        // 0x10
};
GOWC_SIZE(AssetManager, 0x1c);

extern const AssetManagerVt g_asset_manager_base_vt;
extern const render::SharedCountVt g_async_load_count_vt;
void factory_map_erase_subtree(FactoryMap* m, FactoryMap::Node* n);
void factory_map_erase(FactoryMap::Node** out, FactoryMap* m, FactoryMap::Node* where);
void asset_manager_remove_factory(AssetManager* m, u32 type);

struct AssetDirectory;
struct DirectoryEntry;
struct AssetDirectoryVt {
    void (*dtor)(AssetDirectory* self);      // 0x00
    void (*destroy)(AssetDirectory* self);   // 0x04
    void (*notify)(AssetDirectory* self);    // 0x08
    void (*slot_0c)(AssetDirectory* self, AssetHandle* handle);  // 0x0c
    void (*add)(AssetDirectory* self, AssetHandle* handle, game::StdString* name);   // 0x10
    u32 (*type)(AssetDirectory* self);       // 0x14
    DirectoryEntry* (*find)(AssetDirectory* self, const game::StdString* name);  // 0x18
};

struct DirectoryListener {
    bep<void> object;
    bfn<void()> fn;
    be<u32> extra;
};

struct AssetNameEntry {
    game::StdString name;    // 0x00
    AssetHandle handle;      // 0x1c
    AssetNameEntry(const AssetNameEntry& o);
    ~AssetNameEntry();
};
struct AssetNameKeyOf {
    const game::StdString& operator()(const AssetNameEntry& e) const { return e.name; }
};
struct AssetNameLess {
    bool operator()(const game::StdString& a, const game::StdString& b) const;
};
using AssetNameMap = ps3std::Tree<AssetNameEntry, AssetNameKeyOf, AssetNameLess>;

struct DirectoryStamp {
    be<u32> words[6];
};
struct DirectoryEntry {
    game::StdString name;      // 0x00
    DirectoryStamp stamp;      // 0x1c
    AssetHandle handle;        // 0x34
    DirectoryEntry() = default;
    DirectoryEntry(const DirectoryEntry& o);
    ~DirectoryEntry();
};
static_assert(sizeof(DirectoryEntry) == 0x40);
struct DirectoryEntryKey {
    const game::StdString& operator()(const DirectoryEntry& e) const { return e.name; }
};
struct DirectoryPattern {
    bep<void> px;                    // 0x00
    bep<render::SharedCount> pn;     // 0x04
    DirectoryPattern() = default;
    DirectoryPattern(const DirectoryPattern& o) : px(o.px), pn(o.pn) {
        if (pn) render::shared_add_ref(pn.get());
    }
    DirectoryPattern& operator=(const DirectoryPattern& o) {
        render::SharedCount* n = o.pn.get();
        if (n) render::shared_add_ref(n);
        render::SharedCount* old = pn.get();
        px = o.px;
        pn = n;
        if (old) render::shared_release_out(old);
        return *this;
    }
    ~DirectoryPattern() {
        if (pn) render::shared_release_out(pn.get());
    }
};
static_assert(sizeof(DirectoryPattern) == 8);

using DirectoryEntryMap = ps3std::Tree<DirectoryEntry, DirectoryEntryKey, AssetNameLess>;

struct AssetDirectory {
    bep<const AssetDirectoryVt> vt;            // 0x00
    DirectoryEntryMap entries;                 // 0x04
    ps3std::vector<DirectoryPattern> patterns;   // 0x10
    ps3std::vector<DirectoryListener> listeners;   // 0x20
};
GOWC_SIZE(AssetDirectory, 0x30);


struct PackageDeps {
    game::StdString name;                     // 0x00
    ps3std::vector<ps3std::string> deps;      // 0x1c
    PackageDeps(const PackageDeps& o);
    ~PackageDeps();
};
static_assert(sizeof(PackageDeps) == 0x2c);
struct PackageDepsKeyOf {
    const game::StdString& operator()(const PackageDeps& e) const { return e.name; }
};

using PackageDepsMap = ps3std::Tree<PackageDeps, PackageDepsKeyOf, AssetNameLess>;

struct PackageLoader;
struct PackageLoaderVt {
    void (*add_asset)(PackageLoader* self, game::StdString* name, AssetHandle* handle);
    void (*find)(AssetHandle* out, PackageLoader* self, game::StdString* name);
    HandleSet* (*open_set)(HandleSet* out, PackageLoader* self, game::StdString* name);
    ps3std::vector<ps3std::string>* (*load_dependencies)(PackageLoader* self, const game::StdString* name);
    void (*slot_10)();                      // 0x10
    void (*set_directory)(PackageLoader* self, AssetDirectory* dir);   // 0x14
    AssetDirectory* (*directory)(PackageLoader* self);   // 0x18
    AssetManager* (*manager)(PackageLoader* self);       // 0x1c
};

struct PackageLoader {
    bep<const PackageLoaderVt> vt;              // 0x00
    bep<AssetManager> manager;                  // 0x04
    AssetNameMap assets_by_name;                // 0x08
    PackageDepsMap assets;                      // 0x14
    render::SharedPtr<AssetDirectory> directory;   // 0x20
};
GOWC_SIZE(PackageLoader, 0x28);

extern bep<PackageLoader> g_package_loader;
extern const PackageLoaderVt g_package_loader_vt;
extern const AssetManagerVt g_asset_manager_vt;

void asset_manager_construct(AssetManager* m);
void asset_factory_make(AssetFactory* out, u32 zero, void (*fn)());
void asset_manager_add_factory(AssetManager* m, u32 type, const AssetFactory& f);
extern const AssetDirectoryVt g_asset_directory_vt;
extern const AssetHandleVt g_handle_directory_vt;
extern const AssetDirectoryVt g_asset_directory_base_vt;
void directory_map_erase_subtree(DirectoryEntryMap* m, DirectoryEntryMap::Node* n);
void directory_map_insert_at(DirectoryEntryMap::Node** out, DirectoryEntryMap* m, bool addleft,
                             DirectoryEntryMap::Node* where, const DirectoryEntry* value);
void pattern_vec_insert(DirectoryPattern** out, ps3std::vector<DirectoryPattern>* v, DirectoryPattern* where,
                        const DirectoryPattern* val);
void asset_directory_construct(AssetDirectory* d);
void asset_directory_dtor(AssetDirectory* d);
void asset_directory_destroy(AssetDirectory* d);
void asset_directory_notify(AssetDirectory* d);
void asset_directory_register(AssetDirectory* d, AssetHandle* handle);
void asset_directory_add(AssetDirectory* d, AssetHandle* handle, game::StdString* name);
void asset_directory_add_pattern(AssetDirectory* d, const game::StdString* pattern);
bool asset_directory_reload_dollar(AssetDirectory* d, const game::StdString* name);
void asset_directory_add_listener(AssetDirectory* d, const DirectoryListener& l);
void asset_directory_remove_listener(AssetDirectory* d, const DirectoryListener* key);
DirectoryEntry* asset_directory_find(AssetDirectory* d, const game::StdString* name);
constexpr u32 kDirectorySimple = 0x534d504c;
void package_loader_construct(PackageLoader* l, AssetManager* m);
ps3std::vector<ps3std::string>* package_loader_load_dependencies(PackageLoader* self,
                                                                 const game::StdString* name);

}
