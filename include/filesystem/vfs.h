#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Nanotron::Filesystem {
class VFS {
public:
  static constexpr uint8_t VFS_VERSION = 0;
  static VFS *LoadFS();
  bool Read(const std::string &path, std::string &buffer);
  bool Write(const std::string &path, const std::string &buffer);
  bool Exists(const std::string &path);
  bool IsReadOnly(const std::string &path);
  bool CreateFile(const std::string &path);
  bool CreateFolder(const std::string &path);
  bool RemoveFile(const std::string &path);
  bool RemoveFolder(const std::string &path);
  std::vector<std::string> ListFiles(const std::string &path);
  std::vector<std::string> ListFolders(const std::string &path);
  void SaveHome();
  void SaveSystem();

private:
  struct VFile {
    std::string Name;
    std::string Content;
    bool isReadOnly;
  };
  struct VFolder {
    std::string Name;
    bool isReadOnly;

    std::unordered_map<std::string, std::unique_ptr<VFile>> Files;
    std::unordered_map<std::string, std::unique_ptr<VFolder>> Folders;
  };

  VFolder system;
  VFolder home;

  static std::string GetDataRoot();
  std::vector<std::string> SplitPath(const std::string &path);
  VFolder *ResolveFolder(const std::vector<std::string> &parts);

  std::string SerializeFolder(const VFolder &folder);
  std::string SerializeImage(const VFolder &folder);
  VFolder DeserializeFolder(const std::string &data, size_t &offset);
  VFolder DeserializeImage(const std::string &data);
  void SaveImage(const VFolder &folder, const std::string &path);
  VFolder LoadImage(const std::string &path);
};
} // namespace Nanotron::Filesystem
