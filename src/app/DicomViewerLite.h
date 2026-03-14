
// DicomViewerLite.h : main header file for the DicomViewerLite application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CDicomViewerLiteApp:
// See DicomViewerLite.cpp for the implementation of this class
//

class CDicomViewerLiteApp : public CWinAppEx
{
public:
	CDicomViewerLiteApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	UINT  m_nAppLook;
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CDicomViewerLiteApp theApp;
