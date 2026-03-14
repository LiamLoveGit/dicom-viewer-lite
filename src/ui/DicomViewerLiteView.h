
// DicomViewerLiteView.h : interface of the CDicomViewerLiteView class
//

#pragma once


class CDicomViewerLiteView : public CView
{
protected: // create from serialization only
	CDicomViewerLiteView() noexcept;
	DECLARE_DYNCREATE(CDicomViewerLiteView)

// Attributes
public:
	CDicomViewerLiteDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CDicomViewerLiteView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in DicomViewerLiteView.cpp
inline CDicomViewerLiteDoc* CDicomViewerLiteView::GetDocument() const
   { return reinterpret_cast<CDicomViewerLiteDoc*>(m_pDocument); }
#endif

