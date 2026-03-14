
// DicomViewerLiteView.cpp : implementation of the CDicomViewerLiteView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "DicomViewerLite.h"
#endif

#include "DicomViewerLiteDoc.h"
#include "DicomViewerLiteView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CDicomViewerLiteView

IMPLEMENT_DYNCREATE(CDicomViewerLiteView, CView)

BEGIN_MESSAGE_MAP(CDicomViewerLiteView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CDicomViewerLiteView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// CDicomViewerLiteView construction/destruction

CDicomViewerLiteView::CDicomViewerLiteView() noexcept
{
	// TODO: add construction code here

}

CDicomViewerLiteView::~CDicomViewerLiteView()
{
}

BOOL CDicomViewerLiteView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CDicomViewerLiteView drawing

void CDicomViewerLiteView::OnDraw(CDC* pDC)
{
	CDicomViewerLiteDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if (pDoc->m_pixelData) {
		auto* frame = pDoc->m_pixelData.get();

		// 构造位图信息头
		BITMAPINFO bmi = { 0 };
		bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmi.bmiHeader.biWidth = frame->width;
		bmi.bmiHeader.biHeight = -frame->height; // 负号表示图像是从上往下传的
		bmi.bmiHeader.biPlanes = 1;
		bmi.bmiHeader.biBitCount = 24; // 对应 DicomLoader 转出的 RGB 888
		bmi.bmiHeader.biCompression = BI_RGB;

		// 设置高质量缩放模式
		pDC->SetStretchBltMode(HALFTONE);

		// 绘制到窗口
		::StretchDIBits(
			pDC->GetSafeHdc(),
			0, 0, frame->width, frame->height, // 目标位置
			0, 0, frame->width, frame->height, // 源位置
			frame->bufferRGB.data(),
			&bmi,
			DIB_RGB_COLORS,
			SRCCOPY
		);
	}
}


// CDicomViewerLiteView printing


void CDicomViewerLiteView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CDicomViewerLiteView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CDicomViewerLiteView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CDicomViewerLiteView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CDicomViewerLiteView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CDicomViewerLiteView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CDicomViewerLiteView diagnostics

#ifdef _DEBUG
void CDicomViewerLiteView::AssertValid() const
{
	CView::AssertValid();
}

void CDicomViewerLiteView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CDicomViewerLiteDoc* CDicomViewerLiteView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDicomViewerLiteDoc)));
	return (CDicomViewerLiteDoc*)m_pDocument;
}
#endif //_DEBUG


// CDicomViewerLiteView message handlers
