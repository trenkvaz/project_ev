#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <napi.h>
#include "structures_ev.h"



vector<int> getVectorFromArrayJS(Napi::Array jsArray){
        vector<int> result;
        int length = jsArray.Length();
        /* std::vector<int64_t> cppVector;
        cppVector.reserve(length); */
        result.reserve(length);
        for (int i = 0; i < length; ++i)
        {
             Napi::Value val = jsArray[i];
             int v = val.As<Napi::Number>().Int32Value();
             result.push_back(v);
        }
        return result;
}

Napi::Array getArrayJSFromVector(const Napi::Env& env, const vector<int64_t>& vector1){
    size_t size_vector =  vector1.size();
     Napi::Array array = Napi::Array::New(env, size_vector);
    for (size_t i = 0; i < size_vector; ++i) {
        array[i] = Napi::BigInt::New(env, vector1[i]);
    }

    return array;
}
Napi::BigInt64Array getArrayJSFromVector1(const Napi::Env& env, const vector<int64_t>& vector1){
    size_t size_vector =  vector1.size();
    Napi::BigInt64Array array = Napi::BigInt64Array::New(env, size_vector);
    memcpy(array.Data(), vector1.data(), size_vector * sizeof(int64_t));
    return array;
}


Napi::Buffer<uint8_t> getArrayJSFromVector2(const Napi::Env& env, vector<int64_t> vector1){
    size_t size_vector =  vector1.size();
  // Napi::Buffer<int64_t> buffer = Napi::Buffer<int64_t>::Copy(env, vector1.data(), size_vector);

   int64_t* data = vector1.data();
   size_t byteLength = size_vector * sizeof(int64_t);

   auto finalizer = [](Napi::Env env, void* data) {
       // Освобождать память, если нужно (например, если выделяли через new)
       // Если это память std::vector, ничего делать не надо!
   };


        Napi::Buffer<uint8_t> buffer = Napi::Buffer<uint8_t>::New(env, reinterpret_cast<uint8_t*>(data), byteLength, finalizer);
        return buffer;
}


Napi::Int32Array getArrayJSFromVector3(const Napi::Env& env, const std::vector<int>& vector1) {
    size_t size_vector = vector1.size();
    Napi::Int32Array array = Napi::Int32Array::New(env, size_vector);
    memcpy(array.Data(), vector1.data(), size_vector * sizeof(int));
    return array;
}




/*start_condition ConvertFromJsStart_condition(const Napi::Object& obj) {

        start_condition cond;
        cond.width = obj.Get("width").As<Napi::Number>().Int32Value();
        cond.height = obj.Get("height").As<Napi::Number>().Int32Value();
        cond.isBoard = obj.Get("isBoard").As<Napi::Boolean>().Value();

        // Читаем массив ландшафтов
        //Napi::Array jsArray = obj.Get("landscapes").As<Napi::Array>();
        cond.landscapes = getVectorFromArrayJS(obj.Get("landscapes").As<Napi::Array>());
        cond.encoding = getVectorFromArrayJS(obj.Get("encoding").As<Napi::Array>());
        *//* uint32_t length = jsArray.Length();
         *//**//* std::vector<int64_t> cppVector;
        cppVector.reserve(length); *//**//*
        //cond.landscapes.reserve(length);
        for (uint32_t i = 0; i < length; ++i) {
             Napi::Value val = jsArray[i];

                 uint32_t v = val.As<Napi::Number>().Int32Value();
                 cond.landscapes.push_back(v);
                } *//*
        //cond.landscapes = cppVector;
        return cond;
}*/




// Функция для создания объекта JavaScript из структуры landscape
/*
Napi::Object make_landscape_object(const Napi::Env& env, const landscape& land) {
    Napi::Object obj = Napi::Object::New(env);
    obj.Set("x", Napi::Number::New(env, land.x));
    obj.Set("y", Napi::Number::New(env, land.y));
    obj.Set("move_rule", Napi::Number::New(env, land.move_rule));
    return obj;
}
 */


