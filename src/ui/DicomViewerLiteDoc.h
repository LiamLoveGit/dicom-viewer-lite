
// DicomViewerLiteDoc.h : interface of the CDicomViewerLiteDoc class
//


#pragma once

#include "../dicom/DicomLoader.h"

class CDicomViewerLiteDoc : public CDocument
{
protected: // create from serialization only
	CDicomViewerLiteDoc() noexcept;
	DECLARE_DYNCREATE(CDicomViewerLiteDoc)

// Attributes
public:
	std::unique_ptr<RawPixelData> m_pixelData;
// Operations
public:

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// Implementation
public:
	virtual ~CDicomViewerLiteDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Helper function that sets search content for a Search Handler
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
public:
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
};
