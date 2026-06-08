'use strict';

const assert = require('node:assert/strict');
const test = require('node:test');
const cpp = require('../index');

test('add calls the C++ calculator', () => {
  assert.equal(cpp.add(20, 22), 42);
});

test('greet returns a string produced by C++', () => {
  assert.equal(cpp.greet('N-API'), 'Hello, N-API from C++!');
});

test('invalid arguments throw type errors', () => {
  assert.throws(() => cpp.add('20', 22), TypeError);
  assert.throws(() => cpp.greet(), TypeError);
});
