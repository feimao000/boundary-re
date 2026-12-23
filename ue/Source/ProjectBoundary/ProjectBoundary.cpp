#include "ProjectBoundary.h"
#include "GameplayTagsManager.h"
#include "Modules/ModuleManager.h"

class FProjectBoundaryModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
		FDefaultGameModuleImpl::StartupModule();
		// 在模块启动时注册本工程使用的标签；不依赖关卡或外部配置文件。
		UGameplayTagsManager& Tags = UGameplayTagsManager::Get();
		for (const TCHAR* Name : { TEXT("Event.Character.Killed"), TEXT("Event.Character.Rescued"),
			TEXT("Event.Character.KillEnemy"), TEXT("Event.Character.ArmorDestroy"),
			TEXT("Event.Character.KnockedDown") })   // bp-a r41: PBGameState_Purge_BP_C listener tag
		{
			Tags.AddNativeGameplayTag(FName(Name), TEXT("ProjectBoundary GES"));
		}
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FProjectBoundaryModule, ProjectBoundary, "ProjectBoundary");
