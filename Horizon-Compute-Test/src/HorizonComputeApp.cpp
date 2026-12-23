#include <Horizon.h>
#include "Horizon/Core/EntryPoint.h"

#include "ComputeLayer.h"


class HorizonEditor : public Horizon::Application
{
public:
	HorizonEditor()
		: Application("Compute Shader Editor")
	{
		PushLayer(new ComputeLayer());
	}

	~HorizonEditor()
	{

	}
};

Horizon::Application* Horizon::CreateApplication()
{
	return new HorizonEditor();
}
