#pragma once

#include <stdio.h>
#include <string>

#ifdef __cplusplus
	extern "C" {
#endif

#include "jpeglib.h"

#ifdef __cplusplus
	}
#endif

#include <setjmp.h>
#include "N3Base.h"

#define HDIB HANDLE
#define PALVERSION   0x300
#define WIDTHBYTES(bits)    (((bits) + 31) / 32 * 4)
#define IS_WIN30_DIB(lpbi)  ((*(LPDWORD)(lpbi)) == sizeof(BITMAPINFOHEADER))
#define DIB_HEADER_MARKER   ((WORD) ('M' << 8) | 'B')

enum {
      ERR_MIN = 0,
      ERR_NOT_DIB = 0,
      ERR_MEMORY,
      ERR_READ,
      ERR_LOCK,
      ERR_OPEN,
      ERR_CREATEPAL,
      ERR_GETDC,
      ERR_CREATEDDB,
      ERR_STRETCHBLT,
      ERR_STRETCHDIBITS,
      ERR_SETDIBITSTODEVICE,
      ERR_STARTDOC,
      ERR_NOGDIMODULE,
      ERR_SETABORTPROC,
      ERR_STARTPAGE,
      ERR_NEWFRAME,
      ERR_ENDPAGE,
      ERR_ENDDOC,
      ERR_SETDIBITS,
      ERR_FILENOTFOUND,
      ERR_INVALIDHANDLE,
      ERR_DIBFUNCTION,
      ERR_MAX
     };

class CJpegFile 
{
public:
	BYTE * JpegFileToRGB(std::string fileName,
						 UINT *width,
						 UINT *height);

	BOOL RGBToJpegFile( std::string fileName,
						BYTE *dataBuf,
						UINT width,
						UINT height,
						BOOL color,
						int quality);

	BOOL GetJPGDimensions(	std::string fileName,
							UINT *width,
							UINT *height);

	BYTE * MakeDwordAlignedBuf( BYTE *dataBuf,
								UINT widthPix,
								UINT height,
								UINT *uiOutWidthBytes);

	BYTE *RGBFromDWORDAligned(	BYTE *inBuf,
								UINT widthPix,
								UINT widthBytes,
								UINT height);

	BOOL VertFlipBuf(	BYTE * inbuf,
						UINT widthBytes,
						UINT height);

	BOOL MakeGrayScale(	BYTE *buf,
						UINT widthPix,
						UINT height);

	BOOL BGRFromRGB(BYTE *buf,
					UINT widthPix,
					UINT height);

	int FAR			PalEntriesOnDevice(HDC hDC);
	WORD FAR		DIBNumColors(LPSTR lpDIB);
	WORD FAR		PaletteSize(LPSTR lpDIB);
	HDIB FAR		BitmapToDIB(HBITMAP hBitmap, HPALETTE hPal);
	HBITMAP FAR		CopyScreenToBitmap(LPRECT lpRect);
	HDIB FAR		CopyScreenToDIB(LPRECT lpRect);
	HANDLE			AllocRoomForDIB(BITMAPINFOHEADER bi, HBITMAP hBitmap);
	HDIB FAR		ChangeBitmapFormat(HBITMAP  hBitmap, WORD wBitCount, DWORD wCompression, HPALETTE hPal);
	DWORD PASCAL	MyWrite(int iFileHandle, VOID FAR *lpBuffer, DWORD dwBytes);
	HPALETTE FAR	GetSystemPalette(void);
	WORD FAR		SaveDIB(HDIB hDib, LPSTR lpFileName);
	RGBQUAD			QuadFromWord(WORD b16);
	BOOL			DibToSamps(	HANDLE hDib,
								int nSampsPerRow,
								struct jpeg_compress_struct cinfo,
								JSAMPARRAY jsmpPixels,
								char* pcsMsg);
	BOOL			JpegFromDib(HANDLE hDib,
								int nQuality,
								std::string csJpeg,
								char* pcsMsg);
	virtual BOOL	EncryptJPEG(HANDLE hDib,
								int nQuality,
								std::string csJpeg,
								char* pcsMsg);

	BOOL			SaveFromDecryptToJpeg(std::string csKsc, std::string csJpeg);
	virtual BOOL	DecryptJPEG(std::string csJpeg);
	virtual BOOL	LoadJpegFile(std::string csJpeg) { return TRUE;}

	virtual void	DrawImage(HDC hDC) {}

	static WORD m_r;
	static WORD m_c1;
	static WORD m_c2;
	static BYTE Encrypt(BYTE plain)
	{
		BYTE cipher;
		cipher = (plain ^ (m_r>>8));
		m_r = (cipher + m_r) * m_c1 + m_c2;
		return cipher;
	}

	static BYTE Decrypt(BYTE cipher)
	{
		BYTE plain;
		plain = (cipher ^ (m_r>>8));
		m_r = (cipher + m_r) * m_c1 + m_c2;
		return plain;
	}

	CJpegFile();
	~CJpegFile();
};
