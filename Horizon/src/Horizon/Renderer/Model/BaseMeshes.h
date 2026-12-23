#pragma once
#include "Model.h"

namespace Horizon
{

	class Icosahedron : public ProceduralMesh
	{
	public:
		Icosahedron(float scale = 1.0f);
	};

	class UVSphere : public ProceduralMesh
	{
	public:
		UVSphere(int slices, int stacks, float scale = 1.0f);
	};

	class Circle : public ProceduralMesh
	{
	public:
		Circle(float cx, float cy, float r, int numSegments);
	};

}