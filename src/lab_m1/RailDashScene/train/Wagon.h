#pragma once

#include "TrainUnit.h"

class Wagon : public TrainUnit
{
public:
	Wagon(Mesh* mainPartMesh, Mesh* wheelMesh);
};