#pragma once

#include "N3Shape.h"
#include <vector>

class CN3ShapeExtra : public CN3Shape  
{
protected:
	struct __Rotation
	{
		float			fRadianPerSec;
		__Vector3		vAxis;
		float			fRadianCur;
		float			fRadianToReach;

		__Rotation()
		{
			memset(this, 0, sizeof(__Rotation));
			vAxis.Set(0,1,0);
		}
	};

	std::vector<__Rotation>	m_Rotations;

public:
	void RotateTo(size_t iPart, const __Vector3& vAxis, float fRadianToReach, float fRadianPerSec, bool bImmediately = false);

	bool Load(HANDLE hFile) override;
	void Tick(float fFrm) override;
	
	void Release() override;
	CN3ShapeExtra();
	virtual ~CN3ShapeExtra();
};
