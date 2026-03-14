
// DicomViewerLiteDoc.cpp : implementation of the CDicomViewerLiteDoc class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "DicomViewerLite.h"
#endif

#include "DicomViewerLiteDoc.h"

#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CDicomViewerLiteDoc

IMPLEMENT_DYNCREATE(CDicomViewerLiteDoc, CDocument)

BEGIN_MESSAGE_MAP(CDicomViewerLiteDoc, CDocument)
END_MESSAGE_MAP()


// CDicomViewerLiteDoc construction/destruction

CDicomViewerLiteDoc::CDicomViewerLiteDoc() noexcept
{
	// TODO: add one-time construction code here

}

CDicomViewerLiteDoc::~CDicomViewerLiteDoc()
{
}

BOOL CDicomViewerLiteDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}




// CDicomViewerLiteDoc serialization

void CDicomViewerLiteDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

#ifdef SHARED_HANDLERS

// Support for thumbnails
void CDicomViewerLiteDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// Modify this code to draw the document's data
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// Support for Search Handlers
void CDicomViewerLiteDoc::InitializeSearchContent()
{
	CString strSearchContent;
	// Set search contents from document's data.
	// The content parts should be separated by ";"

	// For example:  strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CDicomViewerLiteDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CDicomViewerLiteDoc diagnostics

#ifdef _DEBUG
void CDicomViewerLiteDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CDicomViewerLiteDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CDicomViewerLiteDoc commands

BOOL CDicomViewerLiteDoc::OnOpenDocument(LPCTSTR lpszPathName)
{
	// 1. Call base class to handle basic MFC file logic
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;

	// 2. Load the DICOM pixel data using our DicomLoader
	// Note: lpszPathName is the full path of the file selected by the user
	m_pixelData = DicomLoader::LoadFile(lpszPathName);

	if (!m_pixelData)
	{
		AfxMessageBox(_T("Error: Cannot parse this DICOM file."));
		return FALSE;
	}

	// 3. Notify the View to redraw itself to show the new image
	UpdateAllViews(NULL);
	return TRUE;
}
