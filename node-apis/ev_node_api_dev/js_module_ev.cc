#pragma once
#include <napi.h>
//#include "InterfaceEV.h"
#include "structures_ev.h"
#include "state.h"
using namespace std;


unique_ptr<StateEv> globalStateEv = nullptr;

Napi::Value creatStateEV(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    Napi::Object start_conditionJS = info[0].As<Napi::Object>();
    std::vector<int> newBorders = getVectorFromArrayJS(start_conditionJS.Get("borders").As<Napi::Array>());
    std::vector<int> newEnergy = getVectorFromArrayJS(start_conditionJS.Get("energyBlocks").As<Napi::Array>());
    globalStateEv = std::make_unique<StateEv>(newBorders, newEnergy);
    return Napi::String::New(env, "ok");
}





Napi::Object Init(Napi::Env env, Napi::Object exports) {



    exports.Set("creatStateEV", Napi::Function::New(env, creatStateEV));
    return exports;
}





NODE_API_MODULE(js_module_ev, Init);