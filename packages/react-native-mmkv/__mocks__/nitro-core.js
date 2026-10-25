// Mock for nitro-core in Jest environment.
// Nitro V1 specs import the @Apple/@Android decorators as values; they only
// describe native implementations, so no-op factories are enough under Jest.
const decorator = () => () => {}
module.exports = {
  Apple: decorator,
  iOS: decorator,
  Android: decorator,
}
