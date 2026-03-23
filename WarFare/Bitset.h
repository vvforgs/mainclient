#if !defined(AFX_Bitset_h__INCLUDED_)
#define AFX_Bitset_h__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable : 4786)

class CBitset 
{

public:

    CBitset() : m_bits(0), m_size(0) {}

	~CBitset() 
	{
		if(m_bits) 
		{
			delete m_bits;
			m_bits = NULL;
		}
	}

	void Resize(int count) 
	{ 
		m_size = count/32 + 1;

        if(m_bits) 
		{
			delete m_bits;
			m_bits = 0;
		}

		m_bits = new uint32_t[m_size];
		ClearAll();
	}

	void Set(int i) 
	{
		m_bits[i >> 5] |= (1 << (i & 31));
	}

	int On(int i) 
	{
		return m_bits[i >> 5] & (1 << (i & 31 ));
	}

	void Clear(int i) 
	{
		m_bits[i >> 5] &= ~(1 << (i & 31));
	}

	void ClearAll() 
	{
		memset(m_bits, 0, sizeof(uint32_t) * m_size);
	}

private:

	uint32_t *m_bits;
	int m_size;
};

#endif
