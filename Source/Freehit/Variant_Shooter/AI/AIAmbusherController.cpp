
#include "AIAmbusherController.h"
#include "Tasks/AmbusherBehaviorNode.h"
#include "CustomBehaviorTree.h"
#include "SelectorNode.h"
#include "SequenceNode.h"

void AAIAmbusherController::BuildAmbusherBehaviorTree()
{
	BehaviorTree = NewObject<UCustomBehaviorTree>(this);
	if (!IsValid(BehaviorTree)) return;

	USelectorNode* RootSelector = NewObject<USelectorNode>(BehaviorTree);
	if (!IsValid(RootSelector)) return;

	UAmbusherBehaviorNode* RunAwayNode = NewObject<UAmbusherBehaviorNode>(RootSelector);
	if (!IsValid(RunAwayNode)) return;
	RunAwayNode->AmbusherBehavior = EAmbusherBehavior::RunAway;
	RunAwayNode->NodeName = TEXT("TryRunAway");

	USequenceNode* ChaosSequence = NewObject<USequenceNode>(RootSelector);
	if (!IsValid(ChaosSequence)) return;

	UAmbusherBehaviorNode* TriggerChaosNode = NewObject<UAmbusherBehaviorNode>(ChaosSequence);
	if (!IsValid(TriggerChaosNode)) return;
	TriggerChaosNode->AmbusherBehavior = EAmbusherBehavior::TriggerChaos;
	TriggerChaosNode->NodeName = TEXT("TryTriggerChaos");

	UAmbusherBehaviorNode* RelocateNode = NewObject<UAmbusherBehaviorNode>(ChaosSequence);
	if (!IsValid(RelocateNode)) return;
	RelocateNode->AmbusherBehavior = EAmbusherBehavior::Relocate;
	RelocateNode->NodeName = TEXT("TryRelocate");

	ChaosSequence->Children.Add(TriggerChaosNode);
	ChaosSequence->Children.Add(RelocateNode);

	RootSelector->Children.Add(RunAwayNode);
	RootSelector->Children.Add(ChaosSequence);

	BehaviorTree->RootNode = RootSelector;
}