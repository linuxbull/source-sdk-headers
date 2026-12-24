#pragma once
#include "tier0/platform.h"

enum eEconItemOrigin
{
	kEconItemOrigin_Invalid = -1,
	kEconItemOrigin_Drop = 0,
	kEconItemOrigin_Achievement,
	kEconItemOrigin_Purchased,
	kEconItemOrigin_Traded,
	kEconItemOrigin_Crafted,
	kEconItemOrigin_StorePromotion,
	kEconItemOrigin_Gifted,
	kEconItemOrigin_SupportGranted,
	kEconItemOrigin_FoundInCrate,
	kEconItemOrigin_Earned,
	kEconItemOrigin_ThirdPartyPromotion,
	kEconItemOrigin_GiftWrapped,
	kEconItemOrigin_HalloweenDrop,
	kEconItemOrigin_PackageItem,
	kEconItemOrigin_Foreign,
	kEconItemOrigin_CDKey,
	kEconItemOrigin_CollectionReward,
	kEconItemOrigin_PreviewItem,
	kEconItemOrigin_SteamWorkshopContribution,
	kEconItemOrigin_PeriodicScoreReward,
	kEconItemOrigin_MvMMissionCompletionReward,
	kEconItemOrigin_MvMSquadSurplusReward,
	kEconItemOrigin_RecipeOutput,
	kEconItemOrigin_QuestDrop,
	kEconItemOrigin_QuestLoanerItem,
	kEconItemOrigin_TradeUp,
	kEconItemOrigin_ViralCompetitiveBetaPassSpread,
	kEconItemOrigin_CYOABloodMoneyPurchase,
	kEconItemOrigin_Paintkit,
	kEconItemOrigin_UntradableFreeContractReward,
	kEconItemOrigin_Max,
};

typedef uint64	itemid_t;
typedef uint16	item_definition_index_t;
typedef uint16	attrib_definition_index_t;
typedef uint32	attrib_value_t;
typedef uint8	style_index_t;
typedef uint32	RTime32;

const uint64 INVALID_ITEM_ID							= (itemid_t)-1;
const item_definition_index_t INVALID_ITEM_DEF_INDEX	= ((item_definition_index_t)-1);
const attrib_definition_index_t INVALID_ATTRIB_DEF_INDEX= ((attrib_definition_index_t)-1);
