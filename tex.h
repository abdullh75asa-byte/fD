// tex.h
#pragma once
#include <d3d11.h>
#include <string>
namespace Tex { void Init(ID3D11Device*); ID3D11ShaderResourceView* Get(const std::string& url); void Clear(); }