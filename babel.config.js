module.exports = {
  presets: ['module:@react-native/babel-preset'],
  env: {
    test: {
      presets: [
        ['@babel/preset-env', { targets: { node: 'current' } }],
        ['@babel/preset-react', { runtime: 'automatic' }],
        '@babel/preset-typescript'
      ],
      // Nitro V1 specs are decorated `declare class`es. preset-typescript drops
      // them, but the parser must accept the decorator syntax first.
      plugins: [['@babel/plugin-syntax-decorators', { version: '2023-11' }]]
    }
  }
}
