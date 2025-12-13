#include "filesystem/vfs.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <sys/types.h>
#include <vector>

#include "file.h"

namespace Nanotron::Filesystem {
VFS *VFS::LoadFS() {
  VFS *vfs = new VFS();
  vfs->home = vfs->LoadImage(GetDataRoot() + "/home.bin");
  vfs->system = vfs->LoadImage(GetDataRoot() + "/system.bin");
  return vfs;
}

bool VFS::Read(const std::string &path, std::string &buffer) {
  auto split = SplitPath(path);
  if (split.size() < 2)
    return false;

  VFolder *folder = ResolveFolder(split);
  if (!folder) {
    return false;
  }

  std::string &name = split.back();

  auto file = folder->Files.find(name);
  if (file == folder->Files.end()) {
    return false;
  }

  buffer = file->second->Content;
  return true;
}

bool VFS::Write(const std::string &path, const std::string &buffer) {
  auto split = SplitPath(path);
  if (split.size() < 2)
    return false;

  VFolder *folder = ResolveFolder(split);
  if (!folder) {
    return false;
  }

  std::string &name = split.back();

  auto file = folder->Files.find(name);
  if (file == folder->Files.end()) {
    return false;
  }

  file->second->Content = buffer;
  return true;
}

bool VFS::Exists(const std::string &path) {
  auto split = SplitPath(path);
  if (split.empty()) {
    return false;
  }
  if (split.size() == 1) {
    return split[0] == "system" || split[0] == "home";
  }
  VFolder *folder = ResolveFolder(split);

  if (!folder) {
    return false;
  }

  std::string &name = split.back();

  if (folder->Files.find(name) != folder->Files.end()) {
    return true;
  }

  if (folder->Folders.find(name) != folder->Folders.end()) {
    return true;
  }

  return false;
}

bool VFS::IsReadOnly(const std::string &path) {
  auto split = SplitPath(path);
  if (split.empty()) {
    return false;
  }
  if (split.size() == 1) {
    return split[0] == "system";
  }
  VFolder *parent = ResolveFolder(split);

  if (!parent) {
    return false;
  }

  std::string &name = split.back();

  auto file = parent->Files.find(name);
  if (file != parent->Files.end()) {
    return file->second->isReadOnly;
  }

  auto folder = parent->Folders.find(name);
  if (folder != parent->Folders.end()) {
    return folder->second->isReadOnly;
  }

  return false;
}

bool VFS::CreateFile(const std::string &path) {
  if (Exists(path)) {
    return false;
  }

  auto split = SplitPath(path);
  if (split.empty()) {
    return false;
  }
  if (split.size() == 1) {
    return split[0] == "system";
  }
  VFolder *parent = ResolveFolder(split);

  if (!parent) {
    return false;
  }

  std::string &name = split.back();
  parent->Files.insert({name, std::make_unique<VFile>()});
  return true;
}

bool VFS::CreateFolder(const std::string &path) {
  if (Exists(path)) {
    return false;
  }

  auto split = SplitPath(path);
  if (split.empty()) {
    return false;
  }
  if (split.size() == 1) {
    return split[0] == "system";
  }
  VFolder *parent = ResolveFolder(split);

  if (!parent) {
    return false;
  }

  std::string &name = split.back();
  parent->Folders.insert({name, std::make_unique<VFolder>()});
  return true;
}

bool VFS::RemoveFile(const std::string &path) {
  if (!Exists(path)) {
    return false;
  }

  auto split = SplitPath(path);
  if (split.empty()) {
    return false;
  }
  if (split.size() == 1) {
    return split[0] == "system";
  }
  VFolder *parent = ResolveFolder(split);

  if (!parent) {
    return false;
  }

  std::string &name = split.back();
  parent->Files.erase(name);
  return true;
}

bool VFS::RemoveFolder(const std::string &path) {
  if (!Exists(path)) {
    return false;
  }

  auto split = SplitPath(path);
  if (split.empty()) {
    return false;
  }
  if (split.size() == 1) {
    return split[0] == "system";
  }
  VFolder *parent = ResolveFolder(split);

  if (!parent) {
    return false;
  }

  std::string &name = split.back();
  parent->Folders.erase(name);
  return true;
}

std::vector<std::string> VFS::ListFiles(const std::string &path) {
  auto split = SplitPath(path);
  if (split.empty()) {
    return {};
  }

  VFolder *parent = ResolveFolder(split);
  if (!parent) {
    return {};
  }

  auto folder = parent->Folders.find(split.back());
  if (folder == parent->Folders.end()) {
    return {};
  }

  std::vector<std::string> result;
  result.reserve(folder->second->Files.size());

  for (auto &kv : folder->second->Files) {
    result.push_back(kv.first);
  }

  return result;
}

std::vector<std::string> VFS::ListFolders(const std::string &path) {
  auto split = SplitPath(path);
  if (split.empty()) {
    return {};
  }

  VFolder *parent = ResolveFolder(split);
  if (!parent) {
    return {};
  }

  auto folder = parent->Folders.find(split.back());
  if (folder == parent->Folders.end()) {
    return {};
  }

  std::vector<std::string> result;
  result.reserve(folder->second->Folders.size());

  for (auto &kv : folder->second->Folders) {
    result.push_back(kv.first);
  }

  return result;
}

void VFS::SaveHome() { SaveImage(home, GetDataRoot() + "/home.bin"); }
void VFS::SaveSystem() { SaveImage(home, GetDataRoot() + "/system.bin"); }

std::string VFS::GetDataRoot() {
#ifdef _WIN32
  const char *env = getenv("XDG_DATA_HOME");
  if (env) {
    return std::string(env) + "\\Nanotron";
  }
  const char *appdata = getenv("APPDATA");
  std::string path = std::string(appdata) + "/Nanotron";
  EnsureDir(path);
  return path;
#endif // _WIN32

  const char *env = getenv("XDG_DATA_HOME");
  if (env) {
    return std::string(env) + "/Nanotron";
  }

#ifdef __APPLE__
  const char *home = getenv("HOME");
  std::string path =
      std::string(home) + "/Library/Application Support/Nanotron";
  EnsureDir(path);
  return path;
#endif // __APPLE__
#ifdef __linux__
  const char *home = getenv("HOME");
  std::string path = std::string(home) + "/.local/share/Nanotron";
  EnsureDir(path);
  return path;
#endif // __linux
}

std::vector<std::string> VFS::SplitPath(const std::string &path) {
  std::vector<std::string> result;
  std::stringstream ss(path);
  std::string item;

  while (getline(ss, item, '/')) {
    result.push_back(item);
  }

  return result;
}

VFS::VFolder *VFS::ResolveFolder(const std::vector<std::string> &parts) {
  if (parts.empty()) {
    return nullptr;
  }

  VFolder *current;
  if (parts[0] == "system") {
    current = &system;
  } else if (parts[0] == "home") {
    current = &home;
  } else {
    return nullptr;
  }

  for (int depth = 1; depth < parts.size() - 1; depth++) {
    const std::string &name = parts[depth];

    auto next = current->Folders.find(name);
    if (next == current->Folders.end()) {
      return nullptr;
    }

    current = next->second.get();
  }

  return current;
}

std::string VFS::SerializeFolder(const VFolder &folder) {
  std::string result;
  uint8_t flags = 0b00000001;
  if (folder.isReadOnly) {
    flags |= 0b00000010;
  }
  result += flags;

  uint16_t child_count = folder.Folders.size() + folder.Files.size();
  result += child_count & 0xff;
  result += (child_count >> 8) & 0xff;

  uint16_t name_size = folder.Name.size();
  result += name_size & 0xff;
  result += (name_size >> 8) & 0xff;
  result += folder.Name;

  for (auto &kv : folder.Folders) {
    result += SerializeFolder(*kv.second);
  }
  for (auto &kv : folder.Files) {
    uint8_t file_flags = 0b00000000;
    if (kv.second->isReadOnly) {
      file_flags |= 0b00000010;
    }
    result += file_flags;

    uint32_t file_length = kv.second->Content.size();
    result += file_length & 0xff;
    result += (file_length >> 8) & 0xff;
    result += (file_length >> 16) & 0xff;
    result += (file_length >> 24) & 0xff;

    uint16_t file_name_size = kv.second->Name.size();
    result += kv.second->Name;
    result += kv.second->Content;
  }
  return result;
}

VFS::VFolder VFS::DeserializeFolder(const std::string &data, size_t &offset) {
  VFolder folder;
  uint8_t flags = data[offset++];
  uint16_t child_count = data[offset] | (data[offset + 1] << 8);
  offset += 2;
  uint16_t name_size = data[offset] | (data[offset + 1] << 8);
  offset += 2;
  std::string name = data.substr(offset, name_size);

  folder.Name = name;
  folder.isReadOnly = flags & 0b00000010;

  for (int i = 0; i < child_count; i++) {
    uint8_t child_flags = data[offset++];
    if (child_flags & 0b00000001) {
      VFolder child = DeserializeFolder(data, offset);
      folder.Folders.insert(
          {child.Name, std::make_unique<VFolder>(std::move(child))});
    } else {
      auto child = std::make_unique<VFile>();
      uint32_t file_length = data[offset++];
      file_length |= data[offset++] << 8;
      file_length |= data[offset++] << 16;
      file_length |= data[offset++] << 24;

      uint16_t child_name_size = data[offset] | (data[offset + 1] << 8);
      offset += 2;
      std::string child_name = data.substr(offset, child_name_size);

      child->Name = child_name;
      child->Content = data.substr(offset, file_length);
      child->isReadOnly = child_flags & 0b00000010;
    }
  }

  return folder;
}

void VFS::SaveImage(const VFolder &folder, const std::string &path) {
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  char version = VFS_VERSION;
  ofs.write(&version, sizeof(version));
  std::string data = SerializeFolder(folder);
  ofs.write(data.data(), data.size());
}

VFS::VFolder VFS::LoadImage(const std::string &path) {
  size_t offset = 1;
  std::string data = LoadTextFile(path);
  if (data == "") {
    SaveImage(VFolder(), path);
    return VFolder();
  }

  if (data[0] != VFS_VERSION) {
    return VFolder();
  }

  return DeserializeFolder(data, offset);
}
} // namespace Nanotron::Filesystem
