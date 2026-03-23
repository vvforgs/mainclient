#pragma once

#include "N3Transform.h"

class CN3Light : public CN3Transform
{
public:
	typedef struct __Light
	{
	public:
		BOOL		bOn;
		int			nNumber;
		int			Type;
		__Vector3	Position;
		__Vector3	Direction;
		float		Range;
		float		Falloff;
		float		Attenuation0;
		float		Attenuation1;
		float		Attenuation2;
		float		Theta;
		float		Phi;
		float		DiffuseR, DiffuseG, DiffuseB, DiffuseA;
		float		AmbientR, AmbientG, AmbientB, AmbientA;
		float		SpecularR, SpecularG, SpecularB, SpecularA;
		
		void		Zero() { memset(this, 0, sizeof(__Light)); }
		void		InitPoint(int nLgtNumber, const __Vector3& vPos, float r, float g, float b, float a, float fRange = 10000.0f, float fAttenuation = 0.5f)
		{
			this->Zero();
			nNumber = nLgtNumber;
			Type = 1;
			Position = vPos;
			DiffuseR = r; DiffuseG = g; DiffuseB = b; DiffuseA = a;
			AmbientR = r * 0.7f;
			AmbientG = g * 0.7f;
			AmbientB = b * 0.7f;
			AmbientA = a;

			Falloff = 1.0f;
			if(fRange < 0.0001f) fRange = 0.0001f;
			Attenuation0 = 1.0f - fAttenuation;
			Attenuation1 = fAttenuation/fRange;
			Attenuation2 = fAttenuation/(fRange*fRange);
			Range = fRange * 4.0f;
			bOn = TRUE;
		}
		void		InitDirection(int nLgtNumber, const __Vector3& vDir, float r, float g, float b, float a)
		{
			this->Zero();
			
			nNumber = nLgtNumber;
			bOn = TRUE;

			Type = 2;
			Direction = vDir;

			DiffuseR = r; DiffuseG = g; DiffuseB = b; DiffuseA = a;
			AmbientR = r * 0.7f;
			AmbientG = g * 0.7f;
			AmbientB = b * 0.7f;
			AmbientA = a;
		}
		void		InitSpot(int nLgtNumber, const __Vector3& vPos, const __Vector3& vDir, float r, float g, float b, float a, float fTheta, float fPhi, float fRange = 10000.0f)
		{
			this->Zero();
			nNumber = nLgtNumber;
			Type = 3;
			Position = vPos;
			Direction = vDir;

			DiffuseR = r; DiffuseG = g; DiffuseB = b; DiffuseA = a;
			AmbientR = r * 0.7f;
			AmbientG = g * 0.7f;
			AmbientB = b * 0.7f;
			AmbientA = a;

			if(fRange < 0.0001f) fRange = 0.0001f;
			Attenuation0 = 1.0f;
			Attenuation1 = 1.0f/(fRange/2.0f);
			Range = fRange;

			Falloff = 1.0f;
			Theta = fTheta;
			Phi = fPhi;
			bOn = TRUE;
		}
	} __Light;

	__Light m_Data;

public:
	void		DirSet(const __Vector3& vDir) { m_Data.Direction = vDir; }
	void		DirSet(float fx, float fy, float fz) { m_Data.Direction.x = fx; m_Data.Direction.y = fy; m_Data.Direction.z = fz; }
	
	void		PosSet(const __Vector3& vPos) { m_vPos = m_Data.Position = vPos; }
	void		PosSet(float fx, float fy, float fz) { m_Data.Position.x = fx; m_Data.Position.y = fy; m_Data.Position.z = fz; m_vPos = m_Data.Position; }

	void		Apply();
	void		Tick(float fFrm = FRAME_SELFPLAY);
	
	bool		Load(HANDLE hFile);
#ifdef _N3TOOL
	bool		Save(HANDLE hFile);
#endif

	void		Release();
	CN3Light();
	virtual ~CN3Light();
};
