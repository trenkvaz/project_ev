#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <napi.h>

using namespace std;


vector<int> getVectorFromArrayJS(Napi::Array jsArray);
Napi::Array getArrayJSFromVector(const Napi::Env& env, const vector<int64_t>& vector1);
Napi::BigInt64Array getArrayJSFromVector1(const Napi::Env& env, const vector<int64_t>& vector1);
Napi::Buffer<uint8_t> getArrayJSFromVector2(const Napi::Env& env, vector<int64_t> vector1);
Napi::Int32Array getArrayJSFromVector3(const Napi::Env& env, const std::vector<int>& vector1);
