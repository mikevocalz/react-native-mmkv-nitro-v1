// Mock for react-native-nitro-modules in Jest environment
module.exports = {
  NitroModules: {
    // Nitro V1: generated `#nitro/*` runtime modules resolve classes lazily
    // through getHybridClass(). MMKV has its own mock, so these are never used.
    getHybridClass: jest.fn(() => {
      return class {}
    }),
    createHybridObject: jest.fn(() => {
      return {}
    }),
  },
}
