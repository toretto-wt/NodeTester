#include <node_api.h>

#include <cstdint>
#include <string>
#include <vector>

#include "calculator.h"

namespace {

void ThrowTypeError(napi_env env, const char* message) {
  napi_throw_type_error(env, nullptr, message);
}

bool ReadInt32(napi_env env, napi_value value, int32_t* result) {
  napi_valuetype type;
  if (napi_typeof(env, value, &type) != napi_ok || type != napi_number) {
    return false;
  }

  return napi_get_value_int32(env, value, result) == napi_ok;
}

napi_value Add(napi_env env, napi_callback_info info) {
  size_t argc = 2;
  napi_value args[2];
  if (napi_get_cb_info(env, info, &argc, args, nullptr, nullptr) != napi_ok ||
      argc != 2) {
    ThrowTypeError(env, "add expects exactly two numbers");
    return nullptr;
  }

  int32_t left;
  int32_t right;
  if (!ReadInt32(env, args[0], &left) || !ReadInt32(env, args[1], &right)) {
    ThrowTypeError(env, "add expects exactly two numbers");
    return nullptr;
  }

  demo::Calculator calculator;
  napi_value result;
  if (napi_create_int32(env, calculator.Add(left, right), &result) != napi_ok) {
    return nullptr;
  }
  return result;
}

napi_value Greet(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value args[1];
  if (napi_get_cb_info(env, info, &argc, args, nullptr, nullptr) != napi_ok ||
      argc != 1) {
    ThrowTypeError(env, "greet expects exactly one string");
    return nullptr;
  }

  napi_valuetype type;
  if (napi_typeof(env, args[0], &type) != napi_ok || type != napi_string) {
    ThrowTypeError(env, "greet expects exactly one string");
    return nullptr;
  }

  size_t length;
  if (napi_get_value_string_utf8(env, args[0], nullptr, 0, &length) != napi_ok) {
    return nullptr;
  }

  std::vector<char> buffer(length + 1);
  if (napi_get_value_string_utf8(
          env, args[0], buffer.data(), buffer.size(), &length) != napi_ok) {
    return nullptr;
  }

  demo::Calculator calculator;
  const std::string greeting = calculator.Greet(
      std::string(buffer.data(), length));

  napi_value result;
  if (napi_create_string_utf8(
          env, greeting.c_str(), greeting.size(), &result) != napi_ok) {
    return nullptr;
  }
  return result;
}

napi_value Init(napi_env env, napi_value exports) {
  napi_property_descriptor properties[] = {
      {"add", nullptr, Add, nullptr, nullptr, nullptr, napi_default, nullptr},
      {"greet", nullptr, Greet, nullptr, nullptr, nullptr, napi_default, nullptr},
  };

  if (napi_define_properties(
          env, exports, sizeof(properties) / sizeof(properties[0]),
          properties) != napi_ok) {
    return nullptr;
  }
  return exports;
}

}  // namespace

NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)
