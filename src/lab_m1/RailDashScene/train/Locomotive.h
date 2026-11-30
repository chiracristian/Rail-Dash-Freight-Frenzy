#pragma once

#include "TrainUnit.h"

class Locomotive : public TrainUnit
{
public:
	Locomotive(Mesh* mainPartMesh, Mesh* wheelMesh);
};