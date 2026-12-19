// bp-b (task-10): K2 rewrite of BP class UMG_DetailedCareerData_C.
#include "PBUIRecompCareerData.h"

#include "Components/TextBlock.h"

void UUMG_DetailedCareerData_C::SetValue(const FText& InTitle, const FText& InText)
{
	// K2: Title->SetText(InTitle); ValueText->SetText(InText)
	if (Title) Title->SetText(InTitle);
	if (ValueText) ValueText->SetText(InText);
}
