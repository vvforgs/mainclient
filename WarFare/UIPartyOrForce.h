#pragma once

#include "GameDef.h"
#include "N3UIBase.h"
#include <list>

typedef std::list<__InfoPartyOrForce>::iterator it_PartyOrForce;

class CUIPartyOrForce : public CN3UIBase
{
protected:
	class CN3UIProgress*	m_pProgress_HPs[MAX_PARTY_OR_FORCE];
	class CN3UIProgress*	m_pProgress_HPReduce[MAX_PARTY_OR_FORCE];
	class CN3UIProgress*	m_pProgress_ETC[MAX_PARTY_OR_FORCE];
	class CN3UIStatic*		m_pStatic_IDs[MAX_PARTY_OR_FORCE];
	class CN3UIArea*		m_pAreas[MAX_PARTY_OR_FORCE];

	std::list<__InfoPartyOrForce>	m_Members;
	size_t		m_iIndexSelected;

public:
	int			m_iPartyOrForce;

public:
	bool OnKeyPress(int iKey) override;
	void Tick() override;
	void		MemberClassChange(int iID, e_Class eClass);
	void		MemberLevelChange(int iID, int iLevel);
	void		MemberHPChange(int iID, int iHP, int iHPMax);
	void		MemberStatusChange(int iID, e_PartyStatus ePS, bool bSuffer);

	void		MemberInfoReInit();
	bool		TargetByIndex(size_t iIndex);

	const __InfoPartyOrForce*	MemberInfoGetByID(int iID, int& iIndexResult);
	const __InfoPartyOrForce*	MemberInfoGetByIndex(size_t iIndex);
	const __InfoPartyOrForce*	MemberInfoGetSelected();
	const __InfoPartyOrForce*	MemberAdd(int iID, const std::string szID, int iLevel, e_Class eClass, int iHP, int iHPMax);
	class CPlayerOther*			MemberGetByNearst(const __Vector3& vPosPlayer);
	bool						MemberRemove(int iID);
	void						MemberDestroy();
	size_t						MemberCount() { return m_Members.size(); }
	void						MemberSelect(size_t iMemberIndex) { if (iMemberIndex > m_Members.size()) return; m_iIndexSelected = iMemberIndex; }

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(class CN3UIBase* pSender, uint32_t dwMsg) override;
	void Render() override;

	void Release() override;
	CUIPartyOrForce();
	virtual ~CUIPartyOrForce();
};
