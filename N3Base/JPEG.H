#ifndef _JPEG_MODULE_BODY_
#define _JPEG_MODULE_BODY_

#include "../shared/types.h"

struct SET
{
	uint8_t C[3];
};

struct DQT
{
	uint8_t Q[64];
};

struct DHT
{
	BOOL Flag;
	int Num;
	uint16_t *HUFFCODE;
	uint8_t *HUFFSIZE;
	uint8_t *HUFFVAL;
	uint16_t MAXCODE[17];
	uint16_t MINCODE[17];
	int VALPTR[17];
	int *PT;
};

struct FRAMEHEADER
{
	uint16_t Y;
	uint16_t X;
	uint8_t Nf;
	uint8_t C[3];
	uint8_t H[3];
	uint8_t V[3];
	uint8_t Tq[3];
};

struct SCANHEADER
{
	uint8_t Ns;
	uint8_t Cs[3];
	uint8_t Td[3];
	uint8_t Ta[3];
	uint8_t Ss;
	uint8_t Se;
	uint8_t Ah;
	uint8_t Al;
};


class CJpeg  
{
public:

	void LoadJPG(LPCSTR FileName);
	void FindSOI();
	void FindDQT();
	void FindDHT();
	void FindSOF();
	void FindSOS();
	void FindETC();
	void Decode();
	void DecodeMCU(int mx, int my);
	void DecodeDU(int N);
	void IDCT();
	void Zigzag();
	void DecodeAC(int Th);
	void DecodeDC(int Th);
	int16_t Extend(uint16_t V, uint8_t T);
	uint16_t Receive(uint8_t SSSS);
	uint8_t hDecode(int Th);
	uint8_t NextByte();
	uint16_t NextBit();
	void ConvertYUV2RGB();
	
	
	void SaveJPG(LPCSTR FileName, int Width, int Height, uint8_t *pp);

	void PutSOI(HANDLE hFile);
	void PutDQT(HANDLE hFile);
	void PutDHT(HANDLE hFile);
	void PutSOF(HANDLE hFile, int Width, int Height);
	void PutSOS(HANDLE hFile);
	void PutEOI(HANDLE hFile);

	void ShotBit(uint8_t Bit);
	void ChargeCode(uint16_t Code, int Size );
	void EncodeDU(int16_t *pos, BOOL Flag, int bWidth);
	void hEncode(int bWidth, int bHeight);
	uint8_t GetCategory(int16_t V);
	void Zigzag2();
	void DCT(int16_t *pos, int bWidth, BOOL Flag);

	int GetHeight();
	int GetWidth();
	
	uint16_t Ri;
	int m_rWidth;
	int m_rHeight;
	uint8_t * pByte;
	
	int cnt;
	
	int16_t *Y;
	int16_t *Cb;
	int16_t *Cr;

	SET *MCU;
	
	uint8_t Hmax;
	uint8_t Vmax;
	
	uint8_t * m_pData;
	uint8_t * m_pBuf;
	int m_Index;
	DQT TbQ[20];
	DHT TbH[20];
	int16_t ZZ[64];
	FRAMEHEADER FrameHeader;
	SCANHEADER ScanHeader;
	int16_t PrevDC[3];

	
	CJpeg();
	virtual ~CJpeg();

};

#endif
