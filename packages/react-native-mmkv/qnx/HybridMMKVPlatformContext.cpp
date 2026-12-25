//
//  HybridMMKVPlatformContext.cpp
//  react-native-mmkv
//
//  QNX and Marathon platform context, built by react-native-qnx.
//

#include "HybridMMKVPlatformContext.hpp"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <regex>
#include <stdexcept>
#include <sys/stat.h>

namespace margelo::nitro::mmkv {

namespace {

  constexpr auto kDefaultDataRoot = "/marathon-data";

  std::runtime_error storageError(const std::string& code, const std::string& detail) {
    return std::runtime_error("mmkv/" + code + ": " + detail);
  }

  // Creates `path` and any missing parents, owner-only. Existing directories are kept as they are.
  void createDirectories(const std::string& path) {
    for (size_t slash = path.find('/', 1);; slash = path.find('/', slash + 1)) {
      std::string prefix = path.substr(0, slash);
      if (mkdir(prefix.c_str(), 0700) != 0 && errno != EEXIST) {
        throw storageError("storage-unavailable", "cannot create " + prefix + ": " + std::strerror(errno));
      }
      if (slash == std::string::npos) {
        break;
      }
    }
    struct stat info {};
    if (stat(path.c_str(), &info) != 0 || !S_ISDIR(info.st_mode)) {
      throw storageError("storage-unavailable", path + " is not a directory");
    }
  }

} // namespace

std::string HybridMMKVPlatformContext::getBaseDirectory() {
  const char* root = std::getenv("RNQNX_DATA_DIR");
  std::string dataRoot = root != nullptr && root[0] != '\0' ? root : kDefaultDataRoot;
  if (dataRoot.front() != '/') {
    throw storageError("storage-unavailable", "RNQNX_DATA_DIR must be an absolute path, got " + dataRoot);
  }
  while (dataRoot.size() > 1 && dataRoot.back() == '/') {
    dataRoot.pop_back();
  }

  const char* appId = std::getenv("RNQNX_APP_ID");
  static const std::regex appIdPattern("[A-Za-z][A-Za-z0-9_]*(\\.[A-Za-z][A-Za-z0-9_]*)+");
  if (appId == nullptr || !std::regex_match(appId, appIdPattern)) {
    throw storageError("app-id-unavailable", "RNQNX_APP_ID must hold the app's reverse-DNS id, so each app gets its own MMKV directory");
  }

  std::string baseDirectory = dataRoot + "/" + appId + "/mmkv";
  createDirectories(baseDirectory);
  return baseDirectory;
}

std::optional<std::string> HybridMMKVPlatformContext::getAppGroupDirectory() {
  return std::nullopt;
}

} // namespace margelo::nitro::mmkv
