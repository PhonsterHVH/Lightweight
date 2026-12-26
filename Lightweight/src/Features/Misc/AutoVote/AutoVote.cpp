#include "AutoVote.h"

#include "../../Players/PlayerUtils.h"

void CAutoVote::UserMessage(bf_read& msgData)
{
	  msgData.ReadByte();
	const int iVoteID = msgData.ReadLong();
	  msgData.ReadByte();
	char sReason[256]; msgData.ReadString(sReason, sizeof(sReason));
	char sTarget[256]; msgData.ReadString(sTarget, sizeof(sTarget));
	const int iTarget = msgData.ReadByte() >> 1;
	msgData.Seek(0);

	if (Vars::Misc::Automation::AutoF2Ignored.Value
		&& (F::PlayerUtils.IsIgnored(iTarget)
		||   H::Entities.IsFriend(iTarget)
		||   H::Entities.InParty(iTarget)))
	{
		I::ClientState->SendStringCmd(std::format("vote {} option2", iVoteID).c_str());
	}
	else if (Vars::Misc::Automation::AutoF1Priority.Value && F::PlayerUtils.IsPrioritized(iTarget)
		&& !H::Entities.IsFriend(iTarget)
		&& !H::Entities.InParty(iTarget))
	{
		I::ClientState->SendStringCmd(std::format("vote {} option1", iVoteID).c_str());
	}
}