#include "JpegFile.h"
#include "..\\N3BASE\\My_3DStruct.h"

#include <time.h>

struct my_error_mgr {
  struct jpeg_error_mgr pub;
  jmp_buf setjmp_buffer;
};

typedef struct my_error_mgr * my_error_ptr;

METHODDEF(void) my_error_exit (j_common_ptr cinfo);

METHODDEF(void) my_error_exit (j_common_ptr cinfo)
{
	my_error_ptr myerr = (my_error_ptr) cinfo->err;

	char buffer[JMSG_LENGTH_MAX];

	(*cinfo->err->format_message) (cinfo, buffer);

	longjmp(myerr->setjmp_buffer, 1);
}

void j_putRGBScanline(BYTE *jpegline, 
						 int widthPix,
						 BYTE *outBuf,
						 int row);

void j_putGrayScanlineToRGB(BYTE *jpegline, 
						 int widthPix,
						 BYTE *outBuf,
						 int row);

WORD CJpegFile::m_r = 1124;
WORD CJpegFile::m_c1 = 52845;
WORD CJpegFile::m_c2 = 22719;

CJpegFile::CJpegFile()
{
}

CJpegFile::~CJpegFile()
{
}

BYTE * CJpegFile::JpegFileToRGB(std::string fileName,
							   UINT *width,
							   UINT *height)
{
	BYTE *dataBuf = nullptr;

	*width=0;
	*height=0;

	struct jpeg_decompress_struct cinfo;
	struct my_error_mgr jerr;
	FILE * infile=nullptr;

	JSAMPARRAY buffer;
	int row_stride;
	char buf[250];

	if ((infile = fopen(fileName.c_str(), "rb")) == nullptr) {
		sprintf(buf, "JPEG :\nCan't open %s\n", fileName.c_str());
		return nullptr;
	}

	cinfo.err = jpeg_std_error(&jerr.pub);
	jerr.pub.error_exit = my_error_exit;

	if (setjmp(jerr.setjmp_buffer)) {
		jpeg_destroy_decompress(&cinfo);

		if (infile!=nullptr)
			fclose(infile);

		if (dataBuf!=nullptr)
		{
			delete [] dataBuf;
		}

		return nullptr;
	}

	jpeg_create_decompress(&cinfo);

	jpeg_stdio_src(&cinfo, infile);

	(void) jpeg_read_header(&cinfo, TRUE);

	(void) jpeg_start_decompress(&cinfo);

	dataBuf=(BYTE *)new BYTE[cinfo.output_width * 3 * cinfo.output_height];
	if (dataBuf==nullptr) {
		jpeg_destroy_decompress(&cinfo);
		fclose(infile);
		return nullptr;
	}

	*width = cinfo.output_width;
	*height = cinfo.output_height;
	
	row_stride = cinfo.output_width * cinfo.output_components;

	buffer = (*cinfo.mem->alloc_sarray)
		((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);

	while (cinfo.output_scanline < cinfo.output_height) {
		(void) jpeg_read_scanlines(&cinfo, buffer, 1);

		if (cinfo.out_color_components==3) {
			j_putRGBScanline(buffer[0], 
								*width,
								dataBuf,
								cinfo.output_scanline-1);
		} else if (cinfo.out_color_components==1) {
			j_putGrayScanlineToRGB(buffer[0], 
								*width,
								dataBuf,
								cinfo.output_scanline-1);
		}
	}

	(void) jpeg_finish_decompress(&cinfo);

	jpeg_destroy_decompress(&cinfo);

	fclose(infile);

	return dataBuf;
}

BOOL CJpegFile::GetJPGDimensions(std::string fileName,
								UINT *width,
								UINT *height)
{
	struct jpeg_decompress_struct cinfo;
	struct my_error_mgr jerr;
	FILE * infile=nullptr;
	char buf[250];

	if ((infile = fopen(fileName.c_str(), "rb")) == nullptr) {
		sprintf(buf, "JPEG :\nCan't open %s\n", fileName.c_str());
		return FALSE;
	}

	cinfo.err = jpeg_std_error(&jerr.pub);
	jerr.pub.error_exit = my_error_exit;

	if (setjmp(jerr.setjmp_buffer)) {
		jpeg_destroy_decompress(&cinfo);
		if (infile!=nullptr)
			fclose(infile);
		return FALSE;
	}

	jpeg_create_decompress(&cinfo);

	jpeg_stdio_src(&cinfo, infile);

	(void) jpeg_read_header(&cinfo, TRUE);

	*width = cinfo.image_width;
	*height = cinfo.image_height;

	jpeg_destroy_decompress(&cinfo);

	fclose(infile);

	return TRUE;
}

BYTE *CJpegFile::RGBFromDWORDAligned(BYTE *inBuf,
									UINT widthPix, 
									UINT widthBytes,
									UINT height)
{
	if (inBuf==nullptr)
		return nullptr;

	BYTE *tmp;
	tmp=(BYTE *)new BYTE[height * widthPix * 3];
	if (tmp==nullptr)
		return nullptr;

	UINT row;

	for (row=0;row<height;row++) {
		memcpy((tmp+row * widthPix * 3), 
				(inBuf + row * widthBytes), 
				widthPix * 3);
	}

	return tmp;
}

BOOL CJpegFile::RGBToJpegFile(std::string fileName, 
							BYTE *dataBuf,
							UINT widthPix,
							UINT height,
							BOOL color, 
							int quality)
{
	if (dataBuf==nullptr)
		return FALSE;
	if (widthPix==0)
		return FALSE;
	if (height==0)
		return FALSE;

	LPBYTE tmp;
	if (!color) {
		tmp = (BYTE*)new BYTE[widthPix*height];
		if (tmp==nullptr) {
			return FALSE;
		}

		UINT row,col;
		for (row=0;row<height;row++) {
			for (col=0;col<widthPix;col++) {
				LPBYTE pRed, pGrn, pBlu;
				pRed = dataBuf + row * widthPix * 3 + col * 3;
				pGrn = dataBuf + row * widthPix * 3 + col * 3 + 1;
				pBlu = dataBuf + row * widthPix * 3 + col * 3 + 2;

				int lum = (int)(.299 * (double)(*pRed) + .587 * (double)(*pGrn) + .114 * (double)(*pBlu));
				LPBYTE pGray;
				pGray = tmp + row * widthPix + col;
				*pGray = (BYTE)lum;
			}
		}
	}

	struct jpeg_compress_struct cinfo;
	FILE * outfile=nullptr;
	int row_stride;

	struct my_error_mgr jerr;

	cinfo.err = jpeg_std_error(&jerr.pub);
	jerr.pub.error_exit = my_error_exit;

	if (setjmp(jerr.setjmp_buffer)) {
		jpeg_destroy_compress(&cinfo);

		if (outfile!=nullptr)
			fclose(outfile);

		if (!color) {
			delete [] tmp;
		}
		return FALSE;
	}

	jpeg_create_compress(&cinfo);

	if ((outfile = fopen(fileName.c_str(), "wb")) == nullptr) {
		char buf[250];
		sprintf(buf, "JpegFile :\nCan't open %s\n", fileName.c_str());
		return FALSE;
	}

	jpeg_stdio_dest(&cinfo, outfile);

	cinfo.image_width = widthPix;
	cinfo.image_height = height;
	if (color) {
		cinfo.input_components = 3;
		cinfo.in_color_space = JCS_RGB;
	} else {
		cinfo.input_components = 1;
		cinfo.in_color_space = JCS_GRAYSCALE;
	}

	jpeg_set_defaults(&cinfo);
	jpeg_set_quality(&cinfo, quality, TRUE);

	jpeg_start_compress(&cinfo, TRUE);

	row_stride = widthPix * 3;

	while (cinfo.next_scanline < cinfo.image_height) {
		LPBYTE outRow;
		if (color) {
			outRow = dataBuf + (cinfo.next_scanline * widthPix * 3);
		} else {
			outRow = tmp + (cinfo.next_scanline * widthPix);
		}

		(void) jpeg_write_scanlines(&cinfo, &outRow, 1);
	}

	jpeg_finish_compress(&cinfo);

	fclose(outfile);

	jpeg_destroy_compress(&cinfo);

	if (!color)
		delete [] tmp;

	return TRUE;
}

void j_putRGBScanline(BYTE *jpegline, 
					 int widthPix,
					 BYTE *outBuf,
					 int row)
{
	int offset = row * widthPix * 3;
	int count;
	for (count=0;count<widthPix;count++) 
	{
		*(outBuf + offset + count * 3 + 0) = *(jpegline + count * 3 + 0);
		*(outBuf + offset + count * 3 + 1) = *(jpegline + count * 3 + 1);
		*(outBuf + offset + count * 3 + 2) = *(jpegline + count * 3 + 2);
	}
}

void j_putGrayScanlineToRGB(BYTE *jpegline, 
							 int widthPix,
							 BYTE *outBuf,
							 int row)
{
	int offset = row * widthPix * 3;
	int count;
	for (count=0;count<widthPix;count++) {
		BYTE iGray;
		iGray = *(jpegline + count);

		*(outBuf + offset + count * 3 + 0) = iGray;
		*(outBuf + offset + count * 3 + 1) = iGray;
		*(outBuf + offset + count * 3 + 2) = iGray;
	}
}

BYTE * CJpegFile::MakeDwordAlignedBuf(BYTE *dataBuf,
									 UINT widthPix,
									 UINT height,
									 UINT *uiOutWidthBytes)
{
	if (dataBuf==nullptr)
		return nullptr;

	UINT uiWidthBytes;
	uiWidthBytes = WIDTHBYTES(widthPix * 24);

	DWORD dwNewsize=(DWORD)((DWORD)uiWidthBytes * (DWORD)height);
	BYTE *pNew;

	pNew=(BYTE *)new BYTE[dwNewsize];
	if (pNew==nullptr) {
		return nullptr;
	}
	
	UINT uiInWidthBytes = widthPix * 3;
	UINT uiCount;
	for (uiCount=0;uiCount < height;uiCount++) {
		BYTE * bpInAdd;
		BYTE * bpOutAdd;
		ULONG lInOff;
		ULONG lOutOff;

		lInOff=uiInWidthBytes * uiCount;
		lOutOff=uiWidthBytes * uiCount;

		bpInAdd= dataBuf + lInOff;
		bpOutAdd= pNew + lOutOff;

		memcpy(bpOutAdd,bpInAdd,uiInWidthBytes);
	}

	*uiOutWidthBytes=uiWidthBytes;
	return pNew;
}

BOOL CJpegFile::VertFlipBuf(BYTE  * inbuf, 
					   UINT widthBytes, 
					   UINT height)
{   
	BYTE  *tb1;
	BYTE  *tb2;

	if (inbuf==nullptr)
		return FALSE;

	UINT bufsize;

	bufsize=widthBytes;

	tb1= (BYTE *)new BYTE[bufsize];
	if (tb1==nullptr) {
		return FALSE;
	}

	tb2= (BYTE *)new BYTE [bufsize];
	if (tb2==nullptr) {
		delete [] tb1;
		return FALSE;
	}
	
	UINT row_cnt;     
	ULONG off1=0;
	ULONG off2=0;

	for (row_cnt=0;row_cnt<(height+1)/2;row_cnt++) {
		off1=row_cnt*bufsize;
		off2=((height-1)-row_cnt)*bufsize;   
		
		memcpy(tb1,inbuf+off1,bufsize);
		memcpy(tb2,inbuf+off2,bufsize);	
		memcpy(inbuf+off1,tb2,bufsize);
		memcpy(inbuf+off2,tb1,bufsize);
	}	

	delete [] tb1;
	delete [] tb2;

	return TRUE;
}        

BOOL CJpegFile::BGRFromRGB(BYTE *buf, UINT widthPix, UINT height)
{
	if (buf==nullptr)
		return FALSE;

	UINT col, row;
	for (row=0;row<height;row++) {
		for (col=0;col<widthPix;col++) {
			LPBYTE pRed, pGrn, pBlu;
			pRed = buf + row * widthPix * 3 + col * 3;
			pGrn = buf + row * widthPix * 3 + col * 3 + 1;
			pBlu = buf + row * widthPix * 3 + col * 3 + 2;

			BYTE tmp;
			tmp = *pRed;
			*pRed = *pBlu;
			*pBlu = tmp;
		}
	}
	return TRUE;
}

BOOL CJpegFile::MakeGrayScale(BYTE *buf, UINT widthPix, UINT height)
{
	if (buf==nullptr)
		return FALSE;

	UINT row,col;
	for (row=0;row<height;row++) {
		for (col=0;col<widthPix;col++) {
			LPBYTE pRed, pGrn, pBlu;
			pRed = buf + row * widthPix * 3 + col * 3;
			pGrn = buf + row * widthPix * 3 + col * 3 + 1;
			pBlu = buf + row * widthPix * 3 + col * 3 + 2;

			int lum = (int)(.299 * (double)(*pRed) + .587 * (double)(*pGrn) + .114 * (double)(*pBlu));

			*pRed = (BYTE)lum;
			*pGrn = (BYTE)lum;
			*pBlu = (BYTE)lum;
		}
	}
	return TRUE;
}

int FAR CJpegFile::PalEntriesOnDevice(HDC hDC)
{
	int nColors;
	
	nColors = GetDeviceCaps(hDC, BITSPIXEL);
	if(nColors > 8) return 0;
	else nColors = 2 << nColors;
	
	if (!nColors)
		nColors = GetDeviceCaps(hDC, NUMCOLORS);
	__ASSERT(nColors, "GetDeviceCaps() Fail");
	return nColors;
}

HPALETTE FAR CJpegFile::GetSystemPalette(void)
{
	HDC hDC;
	static HPALETTE hPal = nullptr;
	HANDLE hLogPal;
	LPLOGPALETTE lpLogPal;
	int nColors;
	
	hDC = GetDC(nullptr);
	if (!hDC)
		return nullptr;
	nColors = PalEntriesOnDevice(hDC);
	if(nColors == 0) return nullptr;
	
	hLogPal = GlobalAlloc(GHND, sizeof(LOGPALETTE) + nColors * sizeof(PALETTEENTRY));
	
	if (!hLogPal)
		return nullptr;
	
	lpLogPal = (LPLOGPALETTE)GlobalLock(hLogPal);
	
	lpLogPal->palVersion = PALVERSION;
	lpLogPal->palNumEntries = nColors;
	
	GetSystemPaletteEntries(hDC, 0, nColors, (LPPALETTEENTRY)(lpLogPal->palPalEntry));
	
	hPal = CreatePalette(lpLogPal);
	
	GlobalUnlock(hLogPal);
	GlobalFree(hLogPal);
	ReleaseDC(nullptr, hDC);
	
	return hPal;
}

WORD FAR CJpegFile::DIBNumColors(LPSTR lpDIB)
{
	WORD wBitCount;
	
	if (IS_WIN30_DIB(lpDIB))
	{
		DWORD dwClrUsed;
		
		dwClrUsed = ((LPBITMAPINFOHEADER)lpDIB)->biClrUsed;
		if (dwClrUsed)
			return (WORD)dwClrUsed;
	}
	
	if (IS_WIN30_DIB(lpDIB))
		wBitCount = ((LPBITMAPINFOHEADER)lpDIB)->biBitCount;
	else
		wBitCount = ((LPBITMAPCOREHEADER)lpDIB)->bcBitCount;
	
	switch (wBitCount)
	{
	case 1:
		return 2;
		
	case 4:
		return 16;
		
	case 8:
		return 256;
		
	default:
		return 0;
	}
}

WORD FAR CJpegFile::PaletteSize(LPSTR lpDIB)
{
	if (IS_WIN30_DIB (lpDIB))
		return (DIBNumColors(lpDIB) * sizeof(RGBQUAD));
	else
		return (DIBNumColors(lpDIB) * sizeof(RGBTRIPLE));
}

HDIB FAR CJpegFile::BitmapToDIB(HBITMAP hBitmap, HPALETTE hPal)
{
	BITMAP bm;
	BITMAPINFOHEADER bi;
	BITMAPINFOHEADER FAR *lpbi;
	DWORD dwLen;
	HANDLE hDIB, h;
	HDC hDC;
	WORD biBits;
	
	if (!hBitmap)
		return nullptr;
	
	if (!GetObject(hBitmap, sizeof(bm), (LPSTR)&bm))
		return nullptr;
	
	if (hPal == nullptr)
		hPal = (HPALETTE)GetStockObject(DEFAULT_PALETTE);
	
	biBits = bm.bmPlanes * bm.bmBitsPixel;
	
	if (biBits <= 1)
		biBits = 1;
	else if (biBits <= 4)
		biBits = 4;
	else if (biBits <= 8)
		biBits = 8;
	else
		biBits = 24;
	
	bi.biSize = sizeof(BITMAPINFOHEADER);
	bi.biWidth = bm.bmWidth;
	bi.biHeight = bm.bmHeight;
	bi.biPlanes = 1;
	bi.biBitCount = biBits;
	bi.biCompression = BI_RGB;
	bi.biSizeImage = 0;
	bi.biXPelsPerMeter = 0;
	bi.biYPelsPerMeter = 0;
	bi.biClrUsed = 0;
	bi.biClrImportant = 0;
	
	dwLen = bi.biSize + PaletteSize((LPSTR)&bi);
	
	hDC = GetDC(nullptr);
	
	hPal = SelectPalette(hDC, hPal, FALSE);
	RealizePalette(hDC);
	
	hDIB = GlobalAlloc(GHND, dwLen);
	
	if (!hDIB)
	{
		SelectPalette(hDC, hPal, TRUE);
		RealizePalette(hDC);
		ReleaseDC(nullptr, hDC);
		return nullptr;
	}
	
	lpbi = (BITMAPINFOHEADER FAR *)GlobalLock(hDIB);
	
	*lpbi = bi;
	
	GetDIBits(hDC, hBitmap, 0, (WORD)bi.biHeight, nullptr, (LPBITMAPINFO)lpbi, DIB_RGB_COLORS);
	
	bi = *lpbi;
	GlobalUnlock(hDIB);
	
	if (bi.biSizeImage == 0)
		bi.biSizeImage = WIDTHBYTES((DWORD)bm.bmWidth * biBits) * bm.bmHeight;
	
	dwLen = bi.biSize + PaletteSize((LPSTR)&bi) + bi.biSizeImage;
	if (h = GlobalReAlloc(hDIB, dwLen, 0))
		hDIB = h;
	else
	{
		GlobalFree(hDIB);
		hDIB = nullptr;
		SelectPalette(hDC, hPal, TRUE);
		RealizePalette(hDC);
		ReleaseDC(nullptr, hDC);
		return nullptr;
	}
	
	lpbi = (BITMAPINFOHEADER FAR *)GlobalLock(hDIB);
	
	if (GetDIBits(hDC, hBitmap, 0, (WORD)bi.biHeight, (LPSTR)lpbi + (WORD)lpbi->biSize + PaletteSize((LPSTR)lpbi), (LPBITMAPINFO)lpbi, DIB_RGB_COLORS) == 0)
	{
		GlobalUnlock(hDIB);
		hDIB = nullptr;
		SelectPalette(hDC, hPal, TRUE);
		RealizePalette(hDC);
		ReleaseDC(nullptr, hDC);
		return nullptr;
	}
	bi = *lpbi;
	
	GlobalUnlock(hDIB);
	SelectPalette(hDC, hPal, TRUE);
	RealizePalette(hDC);
	ReleaseDC(nullptr, hDC);
	
	return hDIB;
}

HBITMAP FAR CJpegFile::CopyScreenToBitmap(LPRECT lpRect)
{
	HDC hScrDC, hMemDC;
	HBITMAP hBitmap, hOldBitmap;
	int nX, nY, nX2, nY2;
	int nWidth, nHeight;
	int xScrn, yScrn;
	
	if (IsRectEmpty(lpRect))
		return nullptr;
	
	hScrDC = CreateDC("DISPLAY", nullptr, nullptr, nullptr);
	hMemDC = CreateCompatibleDC(hScrDC);
	
	nX = lpRect->left;
	nY = lpRect->top;
	nX2 = lpRect->right;
	nY2 = lpRect->bottom;
	
	xScrn = GetDeviceCaps(hScrDC, HORZRES);
	yScrn = GetDeviceCaps(hScrDC, VERTRES);
	
	if (nX < 0)
		nX = 0;
	if (nY < 0)
		nY = 0;
	if (nX2 > xScrn)
		nX2 = xScrn;
	if (nY2 > yScrn)
		nY2 = yScrn;
	nWidth = nX2 - nX;
	nHeight = nY2 - nY;
	
	hBitmap = CreateCompatibleBitmap(hScrDC, nWidth, nHeight);
	
	hOldBitmap = (HBITMAP)SelectObject(hMemDC, hBitmap);
	
	BitBlt(hMemDC, 0, 0, nWidth, nHeight, hScrDC, nX, nY, SRCCOPY);
	
	hBitmap = (HBITMAP)SelectObject(hMemDC, hOldBitmap);
	
	DeleteDC(hScrDC);
	DeleteDC(hMemDC);
	
	return hBitmap;
}

HDIB FAR CJpegFile::CopyScreenToDIB(LPRECT lpRect)
{
	HBITMAP hBitmap;
	HPALETTE hPalette;
	HDIB hDIB = nullptr;
	
	hBitmap = CopyScreenToBitmap(lpRect);
	
	if (!hBitmap)
		return nullptr;
	
	hPalette = GetSystemPalette();
	
	hDIB = BitmapToDIB(hBitmap, hPalette);
	
	DeleteObject(hPalette);
	DeleteObject(hBitmap);
	
	return hDIB;
}

HANDLE CJpegFile::AllocRoomForDIB(BITMAPINFOHEADER bi, HBITMAP hBitmap)
{
	DWORD              dwLen;
	HANDLE             hDIB;
	HDC                hDC;
	LPBITMAPINFOHEADER lpbi;
	HANDLE             hTemp;
	
	dwLen = bi.biSize + PaletteSize((LPSTR) &bi);
	hDIB  = GlobalAlloc(GHND,dwLen);
	
	if (!hDIB)
		return nullptr;
	
	lpbi  = (LPBITMAPINFOHEADER)GlobalLock(hDIB);
	*lpbi = bi;
	
	hDC   = GetDC(nullptr);
	GetDIBits(hDC, hBitmap, 0, (WORD) bi.biHeight, nullptr, (LPBITMAPINFO) lpbi, DIB_RGB_COLORS);
	ReleaseDC(nullptr, hDC);
	
	if (lpbi->biSizeImage == 0)
		lpbi->biSizeImage = WIDTHBYTES((DWORD)lpbi->biWidth * lpbi->biBitCount) * lpbi->biHeight;
	
	dwLen = lpbi->biSize + PaletteSize((LPSTR) &bi) + lpbi->biSizeImage;
	
	GlobalUnlock(hDIB);
	
	if (hTemp = GlobalReAlloc(hDIB,dwLen,0))
		return hTemp;
	else
	{
		GlobalFree(hDIB);
		return nullptr;
	}
}

HDIB FAR CJpegFile::ChangeBitmapFormat(HBITMAP  hBitmap, WORD     wBitCount, DWORD    dwCompression, HPALETTE hPal)
{
	HDC                hDC;
	HDIB               hNewDIB=nullptr;
	BITMAP             Bitmap;
	BITMAPINFOHEADER   bi;
	LPBITMAPINFOHEADER lpbi;
	HPALETTE           hOldPal=nullptr;
	WORD               NewBPP;
	DWORD              NewComp;
	
	if (!hBitmap)
		return nullptr;
	
	if (wBitCount == 0)
	{
		NewComp = dwCompression;
		if (NewComp == BI_RLE4)
			NewBPP = 4;
		else if (NewComp == BI_RLE8)
			NewBPP = 8;
		else
			return nullptr;
	}
	else if (wBitCount == 1 && dwCompression == BI_RGB)
	{
		NewBPP = wBitCount;
		NewComp = BI_RGB;
	}
	else if (wBitCount == 4)
	{
		NewBPP = wBitCount;
		if (dwCompression == BI_RGB || dwCompression == BI_RLE4)
			NewComp = dwCompression;
		else
			return nullptr;
	}
	else if (wBitCount == 8)
	{
		NewBPP = wBitCount;
		if (dwCompression == BI_RGB || dwCompression == BI_RLE8)
			NewComp = dwCompression;
		else
			return nullptr;
	}
	else if (wBitCount == 24 && dwCompression == BI_RGB)
	{
		NewBPP = wBitCount;
		NewComp = BI_RGB;
	}
	else
		return nullptr;
	
	GetObject(hBitmap, sizeof(BITMAP), (LPSTR)&Bitmap);
	
	bi.biSize               = sizeof(BITMAPINFOHEADER);
	bi.biWidth              = Bitmap.bmWidth;
	bi.biHeight             = Bitmap.bmHeight;
	bi.biPlanes             = 1;
	bi.biBitCount           = NewBPP;
	bi.biCompression        = NewComp;
	bi.biSizeImage          = 0;
	bi.biXPelsPerMeter      = 0;
	bi.biYPelsPerMeter      = 0;
	bi.biClrUsed            = 0;
	bi.biClrImportant       = 0;
	
	hNewDIB = (HDIB)AllocRoomForDIB(bi, hBitmap);
	if (!hNewDIB)
		return nullptr;
	
	lpbi = (LPBITMAPINFOHEADER)GlobalLock(hNewDIB);
	
	if (hPal)
	{
		hDC  = GetDC(nullptr);
		hOldPal = SelectPalette(hDC, hPal, FALSE);
		RealizePalette(hDC);
	}
	
	if (!GetDIBits(hDC, hBitmap, 0, (WORD) lpbi->biHeight,
		(LPSTR)lpbi + (WORD)lpbi->biSize + PaletteSize((LPSTR)lpbi),
		(LPBITMAPINFO)lpbi, DIB_RGB_COLORS))
	{
		GlobalUnlock(hNewDIB);
		GlobalFree(hNewDIB);
		hNewDIB = nullptr;
	}
	
	if (hOldPal)
	{
		SelectPalette(hDC, hOldPal, TRUE);
		RealizePalette(hDC);
		ReleaseDC(nullptr, hDC);
	}
	
	if (hNewDIB)
	{
		GlobalUnlock(hNewDIB);
	}
	
	return hNewDIB;
}

DWORD PASCAL CJpegFile::MyWrite(int iFileHandle, VOID FAR *lpBuffer, DWORD dwBytes)
{
	DWORD dwBytesTmp = dwBytes;
	BYTE *hpBuffer = (BYTE *)lpBuffer;
	
	while (dwBytes > 32767)
	{
		if (_lwrite(iFileHandle, (LPSTR)hpBuffer, (WORD)32767) != 32767)
			return 0;
		dwBytes -= 32767;
		hpBuffer += 32767;
	}
	
	if (_lwrite(iFileHandle, (LPSTR)hpBuffer, (WORD)dwBytes) != (WORD)dwBytes)
		return 0;
	return dwBytesTmp;
}

WORD FAR CJpegFile::SaveDIB(HDIB hDib, LPSTR lpFileName)
{
	BITMAPFILEHEADER bmfHdr;
	LPBITMAPINFOHEADER lpBI;
	HANDLE fh;
	DWORD dwDIBSize;
	DWORD nWritten;
	
	if (!hDib)
		return ERR_INVALIDHANDLE;
	fh = CreateFile(lpFileName, GENERIC_READ|GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (fh == INVALID_HANDLE_VALUE)
		return ERR_OPEN;
	
	lpBI = (LPBITMAPINFOHEADER)GlobalLock(hDib);
	if (!lpBI)
		return ERR_LOCK;
	
	if (lpBI->biSize != sizeof(BITMAPINFOHEADER))
	{
		GlobalUnlock(hDib);
		return ERR_NOT_DIB;
	}
	
	bmfHdr.bfType = DIB_HEADER_MARKER;
	
	dwDIBSize = *(LPDWORD)lpBI + PaletteSize((LPSTR)lpBI);
	
	if ((lpBI->biCompression == BI_RLE8) || (lpBI->biCompression == BI_RLE4)) {
		dwDIBSize += lpBI->biSizeImage;
	}
	else {
		DWORD dwBmBitsSize;
		
		dwBmBitsSize = WIDTHBYTES((lpBI->biWidth)*((DWORD)lpBI->biBitCount)) * lpBI->biHeight;
		
		dwDIBSize += dwBmBitsSize;
		
		lpBI->biSizeImage = dwBmBitsSize;
	}
	
	bmfHdr.bfSize = dwDIBSize + sizeof(BITMAPFILEHEADER);
	bmfHdr.bfReserved1 = 0;
	bmfHdr.bfReserved2 = 0;
	
	bmfHdr.bfOffBits = (DWORD)sizeof(BITMAPFILEHEADER) + lpBI->biSize + PaletteSize((LPSTR)lpBI);
	
	BYTE *encrypt_data;
	DWORD encrypt_len, i, j;
	BYTE random_byte[4];

	srand((unsigned)time( nullptr ));
	for(i = 0; i < 4; i++) random_byte[i] = rand() % 0x100;

	encrypt_len = sizeof(BITMAPFILEHEADER)+dwDIBSize+4;
	encrypt_data = new BYTE[encrypt_len];
	for(i = 0, j = 0; i < 4; i++, j++)
	{
		encrypt_data[j] = Encrypt(random_byte[i]);
	}
	for(i = 0; i < sizeof(BITMAPFILEHEADER); i++, j++)
	{
		encrypt_data[j] = Encrypt(*((BYTE *)(&bmfHdr)+i));
	}
	for(i = 0; i < dwDIBSize; i++, j++)
	{
		encrypt_data[j] = Encrypt(*((BYTE *)lpBI + i));
	}
	__ASSERT(j == encrypt_len, "Size Different");
	WriteFile(fh, (LPCVOID)encrypt_data, encrypt_len, &nWritten, nullptr);
	GlobalUnlock(hDib);
	CloseHandle(fh);

	delete[] encrypt_data;

	return 0;
}

RGBQUAD CJpegFile::QuadFromWord(WORD b16)
{
   BYTE bytVals[] =
   {
     0,  16, 24, 32,  40, 48, 56, 64,
     72, 80, 88, 96, 104,112,120,128,
     136,144,152,160,168,176,184,192,
     200,208,216,224,232,240,248,255
   };

   WORD wR = b16;
   WORD wG = b16;
   WORD wB = b16;

   wR <<= 1; wR >>= 11;
   wG <<= 6; wG >>= 11;
   wB <<= 11; wB >>= 11;

   RGBQUAD rgb;

   rgb.rgbReserved = 0;
   rgb.rgbBlue     = bytVals[wB];
   rgb.rgbGreen    = bytVals[wG];
   rgb.rgbRed      = bytVals[wR];

   return rgb;
}

BOOL CJpegFile::DibToSamps(HANDLE           hDib,
				int                         nSampsPerRow,
				struct jpeg_compress_struct cinfo,
				JSAMPARRAY                  jsmpPixels,
				char*                    pcsMsg)
{
	if (hDib == nullptr    ||
		nSampsPerRow <= 0 || pcsMsg == nullptr) 
	{ 
		if (pcsMsg !=nullptr) 
			pcsMsg="Invalid input data"; 
		return FALSE; 
	} 
	
	int r=0, p=0, q=0, b=0, n=0, 
		nUnused=0, nBytesWide=0, nUsed=0, nLastBits=0, nLastNibs=0, nCTEntries=0,
		nRow=0, nByte=0, nPixel=0;
	BYTE bytCTEnt=0;
	LPBITMAPINFOHEADER pbBmHdr = (LPBITMAPINFOHEADER)GlobalLock(hDib);
	
	switch (pbBmHdr->biBitCount)
	{
	case 1:
		nCTEntries = 2;
		break;
		
	case 4:
		nCTEntries = 16;
		break;
		
	case 8:
		nCTEntries = 256;
		break;
		
	case 16:
	case 24:
	case 32:
		nCTEntries = 0;
		break;
		
	default:
		pcsMsg = "Invalid bitmap bit count";
		GlobalUnlock(hDib);
		return FALSE;
	}
	
	DWORD     dwCTab = (DWORD)pbBmHdr + pbBmHdr->biSize;
	LPRGBQUAD pCTab  = (LPRGBQUAD)(dwCTab);
	LPSTR     lpBits = (LPSTR)pbBmHdr +
		(WORD)pbBmHdr->biSize +
		(WORD)(nCTEntries * sizeof(RGBQUAD));
	
	LPBYTE   lpPixels = (LPBYTE)  lpBits;
	RGBQUAD* pRgbQs   = (RGBQUAD*)lpBits;
	WORD*    wPixels  = (WORD*)   lpBits;
	
	switch (pbBmHdr->biBitCount)
	{
	case 1:
		nUsed      = (pbBmHdr->biWidth + 7) / 8;
		nUnused    = (((nUsed + 3) / 4) * 4) - nUsed;
		nBytesWide = nUsed + nUnused;
		nLastBits  = 8 - ((nUsed * 8) - pbBmHdr->biWidth);
		
		for (r=0; r < pbBmHdr->biHeight; r++)
		{
			for (p=0,q=0; p < nUsed; p++) 
			{ 
				nRow=(pbBmHdr->biHeight-r-1) * nBytesWide;
				nByte =  nRow + p;
				
				int nBUsed = (p <(nUsed-1)) ? 8 : nLastBits;
				for(b=0; b < nBUsed;b++) 
				{ 
					bytCTEnt = lpPixels[nByte] << b; 
					bytCTEnt = bytCTEnt >> 7;
					
					jsmpPixels[r][q+0] = pCTab[bytCTEnt].rgbRed;
					jsmpPixels[r][q+1] = pCTab[bytCTEnt].rgbGreen;
					jsmpPixels[r][q+2] = pCTab[bytCTEnt].rgbBlue;
					
					q += 3;
				}
			}
		}
		break;
		
	case 4:
		nUsed      = (pbBmHdr->biWidth + 1) / 2;
		nUnused    = (((nUsed + 3) / 4) * 4) - nUsed;
		nBytesWide = nUsed + nUnused;
		nLastNibs  = 2 - ((nUsed * 2) - pbBmHdr->biWidth);
		
		for (r=0; r < pbBmHdr->biHeight;r++)
		{
			for (p=0,q=0; p < nUsed;p++) 
			{ 
				nRow=(pbBmHdr->biHeight-r-1) * nBytesWide;
				nByte = nRow + p;
				
				int nNibbles = (p < nUsed - 1) ? 2 : nLastNibs;
				
				for(n=0;n < nNibbles;n++)
				{
					bytCTEnt = lpPixels[nByte] << (n*4);
					bytCTEnt = bytCTEnt >> (4-(n*4));
					jsmpPixels[r][q+0] = pCTab[bytCTEnt].rgbRed;
					jsmpPixels[r][q+1] = pCTab[bytCTEnt].rgbGreen;
					jsmpPixels[r][q+2] = pCTab[bytCTEnt].rgbBlue;
					q += 3;
				}
			}
		}
		break;
		
	default:
	case 8:
		nUnused = (((pbBmHdr->biWidth + 3) / 4) * 4) - pbBmHdr->biWidth;
		
		for (r=0;r < pbBmHdr->biHeight; r++)
		{
			for (p=0,q=0; p < pbBmHdr->biWidth; p++,q+=3)
			{
				nRow   = (pbBmHdr->biHeight-r-1) * (pbBmHdr->biWidth + nUnused);
				nPixel =  nRow + p;
				
				jsmpPixels[r][q+0] = pCTab[lpPixels[nPixel]].rgbRed;
				jsmpPixels[r][q+1] = pCTab[lpPixels[nPixel]].rgbGreen;
				jsmpPixels[r][q+2] = pCTab[lpPixels[nPixel]].rgbBlue;
			}
		}
		break;
		
	case 16:
		for (r=0;r < pbBmHdr->biHeight; r++)
		{
			for (p=0,q=0; p < pbBmHdr->biWidth; p++,q+=3)
			{
				nRow    = (pbBmHdr->biHeight-r-1) * pbBmHdr->biWidth;
				nPixel  = nRow + p;
				
				RGBQUAD quad = QuadFromWord(wPixels[nPixel]);
				
				jsmpPixels[r][q+0] = quad.rgbRed;
				jsmpPixels[r][q+1] = quad.rgbGreen;
				jsmpPixels[r][q+2] = quad.rgbBlue;
			}
		}
		break;
		
	case 24:
		nBytesWide =  (pbBmHdr->biWidth*3);
		nUnused    =  (((nBytesWide + 3) / 4) * 4) - nBytesWide;
		nBytesWide += nUnused;
		
		for (r=0;r < pbBmHdr->biHeight;r++)
		{
			for (p=0,q=0;p < (nBytesWide-nUnused); p+=3,q+=3)
			{ 
				nRow = (pbBmHdr->biHeight-r-1) * nBytesWide;
				nPixel  = nRow + p;
				
				jsmpPixels[r][q+0] = lpPixels[nPixel+2];
				jsmpPixels[r][q+1] = lpPixels[nPixel+1];
				jsmpPixels[r][q+2] = lpPixels[nPixel+0];
			}
		}
		break;
		
	case 32:
		for (r=0; r < pbBmHdr->biHeight; r++)
		{
			for (p=0,q=0; p < pbBmHdr->biWidth; p++,q+=3)
			{
				nRow    = (pbBmHdr->biHeight-r-1) * pbBmHdr->biWidth;
				nPixel  = nRow + p;
				
				jsmpPixels[r][q+0] = pRgbQs[nPixel].rgbRed;
				jsmpPixels[r][q+1] = pRgbQs[nPixel].rgbGreen;
				jsmpPixels[r][q+2] = pRgbQs[nPixel].rgbBlue;
			}
		}
		break;
	}

	GlobalUnlock(hDib);

	return TRUE;
}

BOOL CJpegFile::JpegFromDib(HANDLE     hDib,
				 int        nQuality,
				 std::string    csJpeg,
				 char*   pcsMsg)
{
	if (nQuality < 0 || nQuality > 100 ||
		hDib   == nullptr ||
		pcsMsg == nullptr ||
		csJpeg == "")
	{
		if (pcsMsg != nullptr)
			pcsMsg = "Invalid input data";
		
		return FALSE;
	}
	
	pcsMsg = "";
	
	LPBITMAPINFOHEADER lpbi = (LPBITMAPINFOHEADER)GlobalLock(hDib);
	
	struct jpeg_compress_struct cinfo;
	struct jpeg_error_mgr       jerr;
	
	FILE*      pOutFile;
	int        nSampsPerRow;
	JSAMPARRAY jsmpArray;
	
	cinfo.err = jpeg_std_error(&jerr);
	
	jpeg_create_compress(&cinfo);
	
	if ((pOutFile = fopen(csJpeg.c_str(), "wb")) == nullptr)
	{
		pcsMsg = "Cannot open Fail";
		jpeg_destroy_compress(&cinfo);
		GlobalUnlock(hDib);
		return FALSE;
	}
	
	jpeg_stdio_dest(&cinfo, pOutFile);
	
	cinfo.image_width      = lpbi->biWidth;
	cinfo.image_height     = lpbi->biHeight;
	cinfo.input_components = 3;
	cinfo.in_color_space   = JCS_RGB;
	
	jpeg_set_defaults(&cinfo);
	
	jpeg_set_quality(&cinfo, nQuality, TRUE);
	
	jpeg_start_compress(&cinfo, TRUE);
	
	nSampsPerRow = cinfo.image_width * cinfo.input_components; 
	
	jsmpArray = (*cinfo.mem->alloc_sarray)
		((j_common_ptr) &cinfo,
		JPOOL_IMAGE,
		nSampsPerRow,
		cinfo.image_height);
	
	GlobalUnlock(hDib);

	if (DibToSamps(hDib, nSampsPerRow, cinfo, jsmpArray, pcsMsg))
	{
		(void)jpeg_write_scanlines(&cinfo, jsmpArray, cinfo.image_height);
	}
	
	jpeg_finish_compress(&cinfo);
	
	fclose(pOutFile);
	
	jpeg_destroy_compress(&cinfo);
	
	if(strlen(pcsMsg) > 0 )
		return FALSE;
	else
		return TRUE;
}

BOOL CJpegFile::EncryptJPEG(HANDLE hDib, int nQuality, std::string csJpeg, char* pcsMsg)
{
	if(JpegFromDib(hDib, nQuality, csJpeg, pcsMsg) == FALSE)
		return FALSE;

	HANDLE fh;
	DWORD loSize, hiSize;
	BYTE *data_byte;
	DWORD encrypt_len, i;

	fh = CreateFile(csJpeg.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (fh == INVALID_HANDLE_VALUE) return false;

	loSize = GetFileSize(fh, &hiSize);
	if(loSize == INVALID_FILE_SIZE)
	{
		CloseHandle(fh);
		return FALSE;
	}

	data_byte = new BYTE[loSize+8];

	srand((unsigned)time( nullptr ));
	for(i = 0; i < 4; i++) data_byte[i] = rand() % 0x100;

	data_byte[4] = 'K';
	data_byte[5] = 'S';
	data_byte[6] = 'C';
	data_byte[7] = 1;

	ReadFile(fh, (LPVOID)(data_byte+8), loSize, &hiSize, nullptr);
	CloseHandle(fh);

	m_r = 1124;
	encrypt_len = loSize+8;
	for(i = 0; i < encrypt_len; i++)
	{
		data_byte[i] = Encrypt(data_byte[i]);
	}

	fh = CreateFile(csJpeg.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (fh == INVALID_HANDLE_VALUE)
	{
		delete[] data_byte;
		return FALSE;
	}

	WriteFile(fh, (LPCVOID)data_byte, encrypt_len, &hiSize, nullptr);

	CloseHandle(fh);

	delete[] data_byte;

	return TRUE;
}

BOOL CJpegFile::DecryptJPEG(std::string csJpeg)
{
	char szTempName[MAX_PATH] = "";
	std::string szDstpath;
	HANDLE hSrc, hDst;
	BYTE *dst_data, *src_data;
	DWORD dst_len, src_len, src_hlen;
	DWORD result_len, i, j;

	int rfv = csJpeg.rfind('\\');
	szDstpath = csJpeg;
	szDstpath.resize(rfv);
	if(szDstpath.size()== 2) szDstpath += '\\';

	if(GetTempFileName((LPCTSTR)szDstpath.c_str(), "ksc", 0, szTempName) == 0)
	{
		return FALSE;
	}

	hSrc = CreateFile((LPCTSTR)csJpeg.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if(hSrc == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	hDst = CreateFile((LPCTSTR)szTempName, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if(hDst == INVALID_HANDLE_VALUE)
	{
		CloseHandle(hSrc);
		return FALSE;
	}

	src_len = GetFileSize(hSrc, &src_hlen);
	if(src_hlen > 0)
	{
		CloseHandle(hSrc);
		CloseHandle(hDst);
	}
	dst_len = src_len - 8;

	src_data = new BYTE[src_len];
	dst_data = new BYTE[dst_len];

	ReadFile(hSrc, (LPVOID)src_data, src_len, &result_len, nullptr);

	m_r = 1124;
	for(i = 0; i < 4; i++)
	{
		Decrypt(src_data[i]);
	}

	BYTE magic[4];
	for(i = 4; i < 8; i++)
	{
		magic[i-4] = Decrypt(src_data[i]);
	}

	if(magic[0] == 'K' && magic[1] == 'S' && magic[2] == 'C' && magic[3] == 1)
	{
	}
	else
	{
		CloseHandle(hSrc);
		CloseHandle(hDst);
		delete[] dst_data;
		delete[] src_data;
		return FALSE;
	}

	for(j = 0; i < src_len; i++, j++)
	{
		dst_data[j] = Decrypt(src_data[i]);
	}

	WriteFile(hDst, (LPCVOID)dst_data, dst_len, &result_len, nullptr);
	
	CloseHandle(hSrc);
	CloseHandle(hDst);

	delete[] dst_data;
	delete[] src_data;

	LoadJpegFile(szTempName);
	DeleteFile((LPCTSTR)szTempName);

	return TRUE;
}

BOOL CJpegFile::SaveFromDecryptToJpeg(std::string csKsc, std::string csJpeg)
{
	HANDLE hSrc, hDst;
	BYTE *dst_data, *src_data;
	DWORD dst_len, src_len, src_hlen;
	DWORD result_len, i, j;

	hSrc = CreateFile((LPCTSTR)csKsc.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if(hSrc == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}

	hDst = CreateFile((LPCTSTR)csJpeg.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if(hDst == INVALID_HANDLE_VALUE)
	{
		CloseHandle(hSrc);
		return FALSE;
	}

	src_len = GetFileSize(hSrc, &src_hlen);
	if(src_hlen > 0)
	{
		CloseHandle(hSrc);
		CloseHandle(hDst);
	}
	dst_len = src_len - 8;

	src_data = new BYTE[src_len];
	dst_data = new BYTE[dst_len];

	ReadFile(hSrc, (LPVOID)src_data, src_len, &result_len, nullptr);

	m_r = 1124;
	for(i = 0; i < 8; i++)
	{
		Decrypt(src_data[i]);
	}
	for(j = 0; i < src_len; i++, j++)
	{
		dst_data[j] = Decrypt(src_data[i]);
	}

	WriteFile(hDst, (LPCVOID)dst_data, dst_len, &result_len, nullptr);
	
	CloseHandle(hSrc);
	CloseHandle(hDst);

	delete[] dst_data;
	delete[] src_data;

	return TRUE;
}
