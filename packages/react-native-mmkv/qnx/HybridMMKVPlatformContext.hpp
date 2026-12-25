//
//  HybridMMKVPlatformContext.hpp
//  react-native-mmkv
//
//  QNX and Marathon platform context, built by react-native-qnx.
//

#pragma once

#include <NitroMmkv/HybridMMKVPlatformContextSpec.hpp>

namespace margelo::nitro::mmkv {

/**
 * Stores MMKV files in `<data root>/<app id>/mmkv`.
 *
 * The data root is `RNQNX_DATA_DIR` when set, otherwise `/marathon-data`.
 * The app id is `RNQNX_APP_ID`, which the react-native-qnx host sets from the
 * app's identity. Each app gets its own directory, so two apps never open the
 * same MMKV file. QNX has no App Groups.
 */
class HybridMMKVPlatformContext final : public HybridMMKVPlatformContextSpec {
public:
  HybridMMKVPlatformContext() = default;

  std::string getBaseDirectory() override;
  std::optional<std::string> getAppGroupDirectory() override;
};

} // namespace margelo::nitro::mmkv
