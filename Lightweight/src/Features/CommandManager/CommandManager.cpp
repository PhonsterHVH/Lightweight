#include "CommandManager.h"

void CCommandManager::Add(int iPriority, CommandAllowsFn fAllows, const void* pContext)
{
	if (!fAllows || m_iCount >= MAX_CONSTRAINTS)
		return;

	 
	int i = m_iCount++;
	while (i > 0 && m_aConstraints[i - 1].m_iPriority < iPriority)
	{
		m_aConstraints[i] = m_aConstraints[i - 1];
		i--;
	}
	m_aConstraints[i] = { iPriority, fAllows, pContext };
}

int CCommandManager::Resolve(int iBase, int iAttempts, int* piSatisfied) const
{
	int iBest = 0, iBestRank = 0;

	for (int iCommand = iBase; iCommand < iBase + iAttempts; iCommand++)
	{
		 
		 
		int iRank = 0;
		while (iRank < m_iCount && m_aConstraints[iRank].m_fAllows(iCommand, m_aConstraints[iRank].m_pContext))
			iRank++;

		if (iRank > iBestRank)
		{
			iBestRank = iRank;
			iBest = iCommand;
			if (iRank == m_iCount)
				break;  
		}
	}

	if (piSatisfied)
		*piSatisfied = iBestRank;
	return iBest;
}
