#include <Horizon.h>
#include "Horizon/Core/EntryPoint.h"

#include "EditorLayer.h"

namespace Horizon
{
	class HorizonEditor : public Horizon::Application
	{
	public:
		HorizonEditor()
			: Application("Horizon Editor")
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
}