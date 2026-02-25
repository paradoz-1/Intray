// Matrox.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "Matrox.h"
#include <malloc.h>
#include "HitsLightCtrl.h"

#ifdef _DEBUGF
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// Matrox

Matrox::Matrox()
{
    bNoBoard= FALSE;				
  	bPreVisEvenGrab=true;																								
	bFinVisEvenGrab=true;																
	HorPreGrabNo = VerPreGrabNo=0;
	HorFinGrabNo = VerFinGrabNo=0;

    Cam0Exposure=0;
	Cam1Exposure=0;
    Cam0Offset=0;
	Cam0Gain=0;
    Cam1Offset=0;
    Cam1Gain=0;
	m_Pre_EndTray_Check = 0;
	m_Fin_EndTray_Check = 0;

	
}


 long MFTYPE GrabFrame1(long HookType, MIL_ID EventId, void *UserStructPtr)
 {
     //CMarktiApp *App = (CMarktiApp*)AfxGetApp();
 	//Piofunc dio;
 		
 	if(HookType ==M_GRAB_START)
 	{
		CString strMsg;
		strMsg.Format(("[Final]Grab Start"));
		pFrame1->WriteLog(strMsg);
 		//dio.SignalOutput(2);
 		//App->m_Cam0SrtTm = timeGetTime();
 //		pDoc1->m_Cam0ProcSrtTm = timeGetTime();
 
 	
 	}
 	if(HookType ==M_GRAB_END)
 	{																				
 		//pDoc1->Cam0Grabing=false;
 	    //if(pDoc1->m_AutoRunStatus)pView1->WaitExTrigger();
		pFrame1->IoInface.LightOnOff(0,false);

		CString strMsg;
		strMsg.Format(("[Final]Grab End"));
		pFrame1->WriteLog(strMsg);

 		pFrame1->MBoard.ProcessofMatrox1();
 
 		
 	}
 	return(0);
 }



long MFTYPE GrabFrame2(long HookType, MIL_ID EventId, void *UserStructPtr)
{
	//Piofunc dio;
		
	if(HookType ==M_GRAB_START)
	{
		CString strMsg;
		strMsg.Format(("[Pre]Grab Start"));
		pFrame1->WriteLog(strMsg);
		//dio.SignalOutput(12);
		//pDoc1->m_Cam1ProcSrtTm = timeGetTime();
	
	}


	if(HookType ==M_GRAB_END)
	{
		//pDoc1->Cam1Grabing=false;
		//pDoc1->ProcessofMatrox1();
//		pFrame1->IoInface.LightOnOff(1,false);

		CString strMsg;
		strMsg.Format(("[Pre]Grab End"));
		pFrame1->WriteLog(strMsg);

		pFrame1->MBoard.ProcessofMatrox2();
		
	}
	return(0);
}



Matrox::~Matrox()
{

}


BEGIN_MESSAGE_MAP(Matrox, CWnd)
	//{{AFX_MSG_MAP(Matrox)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


//CString str;
//double  m_Time0, m_Time1, m_Time2;

/////////////////////////////////////////////////////////////////////////////
// Matrox message handlers

BOOL Matrox::ProcessofMatrox1(/*void* pBuffer*/)
{
	CString strMsg;
	int PkgCol =theApp.MarkPkg.PkgCol;
	int PkgRow =theApp.MarkPkg.PkgRow;
	int NowShut =0;
	int ShutVerNum =0;
	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum =m_TrayColNum/PkgCol;
	if(m_TrayColNum%PkgCol) HorGrabNum+=1;

	int VerGrabNum =m_TrayRowNum/PkgRow;
	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;

	BYTE* pDest = NULL;
	//BYTE* pReal = NULL;
	BYTE** pStore = NULL;
	if(true == pFrame1->AutoProc.GetFinAutoMode())
	{
		if( pFrame1->m_nFinGrabType == Grab_Default )
		{
			pDest = InspImg[IT_FINAL];
			//pReal = Insp2.InspRealImg;
			pStore = StoreImg[IT_FINAL];
		}
		else if( pFrame1->m_nFinGrabType == Grab_Edge )
		{
			if( (theApp.MarkPkg.bChkFinCrack == TRUE) || (theApp.MarkPkg.bChkFinChipOut == TRUE) )
				CHitsLightCtrl::GetInstance().SetHitsLight(0, TRUE, Grab_Crack);
			pDest = InspImg[IT_FINAL_EDGE];
			//pReal = Insp2.InspRealImg3;
			pStore = StoreImg[IT_FINAL_EDGE];
		}
		else if( pFrame1->m_nFinGrabType == Grab_Crack )
		{
			CHitsLightCtrl::GetInstance().SetHitsLight(0, TRUE, Grab_Edge);
			pDest = InspImg[IT_FINAL_CRACK];
			//pReal = Insp2.InspRealImg3;
			pStore = StoreImg[IT_FINAL_CRACK];
		}
	}
	else
	{
		if( ((Insp1.GetOperationMode()==TESTMODE) || (Insp1.GetOperationMode()==CONTINUTESTMODE) )
			&& (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		{
			if( pFrame1->m_nFinGrabType == Grab_Default )
			{
				pDest = InspImg[IT_FINAL];
				//pReal = Insp2.InspRealImg;
				pStore = StoreImg[IT_FINAL];
			}
			else if( pFrame1->m_nFinGrabType == Grab_Edge)
			{
				if( (theApp.MarkPkg.bChkFinCrack == TRUE) || (theApp.MarkPkg.bChkFinChipOut == TRUE) )
					CHitsLightCtrl::GetInstance().SetHitsLight(0, TRUE, Grab_Crack);
				pDest = InspImg[IT_FINAL_EDGE];
				//pReal = Insp2.InspRealImg3;
				pStore = StoreImg[IT_FINAL_EDGE];
			}
			else if( pFrame1->m_nFinGrabType == Grab_Crack )
			{
				CHitsLightCtrl::GetInstance().SetHitsLight(0, TRUE, Grab_Edge);
				pDest = InspImg[IT_FINAL_CRACK];
				//pReal = Insp2.InspRealImg3;
				pStore = StoreImg[IT_FINAL_CRACK];
			}
		}
		else	// Live Mode
		{
			if( pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE )
			{
				pDest = InspImg[IT_FINAL];
				//pReal = Insp2.InspRealImg;
				pStore = StoreImg[IT_FINAL];
			}
			else if( pFrame1->AutoTeachDlg.m_bFinEdge == TRUE )
			{
				pDest = InspImg[IT_FINAL_EDGE];
				//pReal = Insp2.InspRealImg3;
				pStore = StoreImg[IT_FINAL_EDGE];
			}
			else if( pFrame1->AutoTeachDlg.m_bFinCrack == TRUE )
			{
				pDest = InspImg[IT_FINAL_CRACK];
				//pReal = Insp2.InspRealImg3;
				pStore = StoreImg[IT_FINAL_CRACK];
			}
		}
	}  // end else : Not Auto Mode

	MbufGet(MilImage1,pDest);
//	memcpy( pDest, (byte*)pBuffer, (size_t)IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL );

	//	Cam0Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET","Offset");
	//	Cam0Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN","Gain");
	if(pDest == InspImg[IT_FINAL])
	{
		Cam0Offset = (float)theApp.MarkPkg.SldFinalOffsetVal;
		Cam0Gain = theApp.MarkPkg.SldFinalGainVal;	

		EImageBW8 pEOrgGainImg, pEOrgDstImg;
		pEOrgGainImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pDest, 0);

		pEOrgDstImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pDest, 0);

		ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam0Gain, Cam0Offset);
	}

	if(pDest == InspImg[IT_FINAL_EDGE])
	{
		Cam0Offset = (float)theApp.MarkPkg.SldFinalOffsetVal_Edge;	// EDGE
		Cam0Gain = theApp.MarkPkg.SldFinalGainVal_Edge;		// EDGE

		EImageBW8 pEOrgGainImg, pEOrgDstImg;
		pEOrgGainImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pDest, 0);

		pEOrgDstImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pDest, 0);

		ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam0Gain, Cam0Offset);
	}

	if(pDest == InspImg[IT_FINAL_CRACK])
	{
		Cam0Offset = (float)theApp.MarkPkg.nSldFinalOffsetVal_Crack;	// CRACK
		Cam0Gain = theApp.MarkPkg.fSldFinalGainVal_Crack;	 // CRACK

		EImageBW8 pEOrgGainImg, pEOrgDstImg;
		pEOrgGainImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pDest, 0);

		pEOrgDstImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pDest, 0);

		ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam0Gain, Cam0Offset);
	}


	if(pFrame1->AutoProc.GetFinAutoMode())    //Auto Mode인 경우 
	{
		if(Insp1.GrabNo < MAXSHUTNUM)   
		{
			NowShut =Insp1.GrabNo;

			//ConvertImage(TempInspImg[IT_PRE],1);

			if(Insp1.GrabNo<theApp.MarkPkg.ShutTray-1)
				pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);

			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    NowShut =0;

			if(!bFinVisEvenGrab)
			{
				memcpy(pStore[NowShut], pDest, IMAGE_X_SIZE_FINAL *IMAGE_Y_SIZE_FINAL);
				Insp1.ShutNum = NowShut;
			}
			else
			{
				memcpy(pStore[(VerFinGrabNo+1)*HorGrabNum-HorFinGrabNo-1], pDest, IMAGE_X_SIZE_FINAL *IMAGE_Y_SIZE_FINAL);
				Insp1.ShutNum = (VerFinGrabNo+1)*HorGrabNum-HorFinGrabNo-1;
			}

			//첫번째 그랩일경우
			if(theApp.MarkPkg.bChkFinEdge == TRUE && pFrame1->m_nFinGrabType == Grab_Edge)
			{
				pFrame1->m_nFinGrabType = Grab_Default;
				InternalImageRead(0);
				return TRUE;	// LJW : TRUE Return To Do One more Grab
			}
			//두번째 그랩일 경우
			else if(theApp.MarkPkg.bChkFinEdge == TRUE && ( (theApp.MarkPkg.bChkFinCrack == TRUE) || (theApp.MarkPkg.bChkFinChipOut == TRUE) ) && pFrame1->m_nFinGrabType == Grab_Default)
			{
				pFrame1->m_nFinGrabType = Grab_Crack;
				InternalImageRead(0);
				return TRUE;
			}

			// 			CString strMsg;
			// 			strMsg.Format(("[Final]Inspection Start"));
			// 			pFrame1->WriteLog(strMsg);

			if(!bFinVisEvenGrab)  Insp1._OutletAutoInsp(HorFinGrabNo,VerFinGrabNo);
			else Insp1._OutletAutoInsp(HorGrabNum-HorFinGrabNo-1,VerFinGrabNo);

			// 			strMsg.Format(("[Final]Inspection End"));
			// 			pFrame1->WriteLog(strMsg);

			if(Insp1.GrabNo == theApp.MarkPkg.ShutTray-1)
			{

				pFrame1->MBoard.Insp1.DataWrite();
				Sleep(200);
				pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
				pFrame1->WriteLog("Signal Send [OFINAL_VIS_END_TEST_CLEAR-9]");
				m_Fin_EndTray_Check = 1;

//				pFrame1->IoInface.HitIOLightOnOff(0,false);	// I/O Off for Light	// DK
			}

			HorFinGrabNo++;
			pFrame1->pio.SignalOutput(_OFINAL_VIS_BUSY_CLEAR);
			pFrame1->WriteLog("Signal Send [_OFINAL_VIS_BUSY_CLEAR-7]");

			if(HorFinGrabNo>=HorGrabNum)
			{
				VerFinGrabNo++;
				HorFinGrabNo=0;
				bFinVisEvenGrab=!bFinVisEvenGrab;
			}
			Insp1.GrabNo++;    //Inlet Grab Count 증가
			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}

	else    //Manual Mode 인 경우 
	{	
		if( (Insp1.GetOperationMode()==TESTMODE) || (Insp1.GetOperationMode()==CONTINUTESTMODE) )
		{
			if((pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE))
			{
				//첫번째 그랩일경우
				if(theApp.MarkPkg.bChkFinEdge == TRUE && pFrame1->m_nFinGrabType == Grab_Edge)
				{
					pFrame1->m_nFinGrabType = Grab_Default;
					InternalImageRead(0);
					return TRUE;
				}
				//두번째 그랩일 경우
				else if(theApp.MarkPkg.bChkFinEdge == TRUE && ( (theApp.MarkPkg.bChkFinCrack == TRUE) || (theApp.MarkPkg.bChkFinChipOut == TRUE) ) && pFrame1->m_nFinGrabType == Grab_Default)
				{
					pFrame1->m_nFinGrabType = Grab_Crack;
					InternalImageRead(0);
					return TRUE;
				}
			}
			else if( pFrame1->AutoTeachDlg.m_bFinCrack == TRUE )
			{
				//첫번째 그랩일경우
				if( (theApp.MarkPkg.bChkFinEdge == TRUE)&& ((theApp.MarkPkg.bChkFinChipOut == TRUE) || (theApp.MarkPkg.bChkFinCrack == TRUE)) && pFrame1->m_nFinGrabType == Grab_Edge)
				{
					pFrame1->m_nFinGrabType = Grab_Crack;
					InternalImageRead(0);
					return TRUE;
				}
			}
		}

		Insp1._OutletManualInsp();
	}

//	// Light On		// DK
//	if(!pFrame1->AutoProc.GetFinAutoMode() && Insp1.GetOperationMode() == (-1))
//		pFrame1->IoInface.HitIOLightOnOff(0,true);

	pFrame1->m_nFinGrabType = Grab_Edge;
	if(theApp.MarkPkg.bChkFinEdge == FALSE)
		pFrame1->m_nFinGrabType = Grab_Default;

	return FALSE;
}

BOOL Matrox::ProcessofMatrox2(/*void* pBuffer*/)
{
	CString strMsg;
	int PkgCol =theApp.MarkPkg.PkgCol;
	int PkgRow =theApp.MarkPkg.PkgRow;
	int NowShut =0;
	int ShutVerNum =0;
	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum =m_TrayColNum/PkgCol;
	if(m_TrayColNum%PkgCol) HorGrabNum+=1;

	int VerGrabNum =m_TrayRowNum/PkgRow;
	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;

	//////////////
	BYTE* pDest = NULL;
	BYTE* pReal = NULL;
	BYTE** pStore = NULL;
	//// 1-1. Prepare Image Buffer Copy ( Set Image Buffer for Copy )
	if(true == pFrame1->AutoProc.GetPreAutoMode())	// In AutoRun Mode - Set Image Buffer for Copy
	{
		if( pFrame1->m_bPreEdgeGrab == FALSE )
		{
			pDest = InspImg[IT_PRE];
			pReal = Insp2.InspRealImg;
			pStore = StoreImg[IT_PRE];
		}
		else
		{
			pDest = InspImg[IT_PRE_EDGE];
			pReal = Insp2.InspRealImg_Edge;
			pStore = StoreImg[IT_PRE_EDGE];
		}
	}
	else	// In Manual Mode ( Test Inspection Mode or Live Mode) -  Set Image Buffer for Copy
	{
		if( ((Insp2.GetOperationMode()==TESTMODE) || (Insp2.GetOperationMode()==CONTINUTESTMODE) || (Insp2.GetOperationMode()==TEACHMODE)) 
			&& (pFrame1->AutoTeachDlg.m_bPreEdge == FALSE) )
		{
			if( pFrame1->m_bPreEdgeGrab == FALSE )
			{
				pDest = InspImg[IT_PRE];
				pReal = Insp2.InspRealImg;
				pStore = StoreImg[IT_PRE];
			}
			else
			{
				pDest = InspImg[IT_PRE_EDGE];
				pReal = Insp2.InspRealImg_Edge;
				pStore = StoreImg[IT_PRE_EDGE];
			}
		}
		else	// Live Mode
		{		
			if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE )
			{
				pDest = InspImg[IT_PRE];
				pReal = Insp2.InspRealImg;
				pStore = StoreImg[IT_PRE];
			}
			else
			{
				pDest = InspImg[IT_PRE_EDGE];
				pReal = Insp2.InspRealImg_Edge;
				pStore = StoreImg[IT_PRE_EDGE];
			}
		}

	}
	///////////////

	//// 1-2. Image Buffer Copy ( From Camera to Inner Image Array )
	MbufGet(MilImage2,pDest);
//	memcpy( pDest, (byte*)pBuffer, (size_t)IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE );

	// 	Insp2.inletcallbackTime = timeGetTime();
	// 	
	// 	CString DebugStr;
	// 	DebugStr.Format("[PGM]GrabTime : %d", (Insp2.inletcallbackTime - Insp2.inletGrabTime) );
	// 	
	// 	OutputDebugString(DebugStr);


	//// 1-3. Image Inhancement ( Gain, Offset )
	int ImgPTimeS = timeGetTime();
	if(pDest == InspImg[IT_PRE])
	{
		Cam1Offset = (float)theApp.MarkPkg.SldPreOffsetVal;		// PRE RUN MARK
		Cam1Gain   = theApp.MarkPkg.SldPreGainVal;				// PRE RUN MARK

		EImageBW8 pEOrgGainImg, pEOrgDstImg;
		pEOrgGainImg.SetSize(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE);
		pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, pDest, 0);

		pEOrgDstImg.SetSize(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE);
		pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, pDest, 0);

		ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam1Gain, Cam1Offset);
		//memcpy(Insp2.InspRealImg,pDest,IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);
	}
	if(pDest == InspImg[IT_PRE_EDGE])
	{
		Cam1Offset = (float)theApp.MarkPkg.SldPreOffsetVal_Edge;		// PRE EDGE
		Cam1Gain   = theApp.MarkPkg.SldPreGainVal_Edge;		// PRE EDGE

		EImageBW8 pEOrgGainImg, pEOrgDstImg;
		pEOrgGainImg.SetSize(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE);
		pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, pDest, 0);

		pEOrgDstImg.SetSize(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE);
		pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, pDest, 0);

		ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam1Gain, Cam1Offset);
		//memcpy(Insp2.InspRealImg,pDest,IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);
	}

	//// 1-4. Copy Inhance Image ( For Display??? )
	memcpy(pReal,pDest,IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);



	//// 2. Sequence Processing And do Inspection

	if(pFrame1->AutoProc.GetPreAutoMode())    // Pre Vision AutoRun Mode
	{
		if(Insp2.GrabNo < MAXSHUTNUM)   
		{
			NowShut =Insp2.GrabNo;

			if(Insp2.GrabNo<theApp.MarkPkg.ShutTray-1)
			{
				pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR); // End On
			}

			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    
				NowShut =0;

			if(!bPreVisEvenGrab)
			{
				memcpy(pStore[NowShut], pDest, IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
				Insp2.PreShutNum = NowShut;
			}
			else 
			{
				memcpy(pStore[(VerPreGrabNo+1)*HorGrabNum-HorPreGrabNo-1], pDest, IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
				Insp2.PreShutNum = (VerPreGrabNo+1)*HorGrabNum-HorPreGrabNo-1;
			}

			int ImgPTimeE = timeGetTime();
			CString DebugStr2;
			DebugStr2.Format("[PGM]ImgProCessingTime : %d", (ImgPTimeE - ImgPTimeS) );

			OutputDebugString(DebugStr2);

			//첫번째 그랩일경우
			if(theApp.MarkPkg.bChkPreEdge == TRUE && pFrame1->m_bPreEdgeGrab == FALSE)
			{
				pFrame1->m_bPreEdgeGrab = TRUE;
				InternalImageRead(1);
				return TRUE;
			}


			////////////////
			// 			CString strMsg;
			// 			strMsg.Format(("[Pre]Inspection Start"));
			// 			pFrame1->WriteLog(strMsg);

			if(!bPreVisEvenGrab)  
				Insp2.AutoRunProc(HorPreGrabNo,VerPreGrabNo);
			else 
				Insp2.AutoRunProc(HorGrabNum-HorPreGrabNo-1,VerPreGrabNo);
			// 			strMsg.Format(("[Pre]Inspection End"));
			// 			pFrame1->WriteLog(strMsg);

			if(Insp2.GrabNo == theApp.MarkPkg.ShutTray-1) 
			{
				m_Pre_EndTray_Check  = 1;
				pFrame1->MBoard.Insp2.DataWrite();
				Sleep(100);
				pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);		// END ON
				pFrame1->WriteLog("Signal Send [OPRE_VIS_END_TEST_CLEAR-8]");

//??			pFrame1->IoInface.HitIOLightOnOff(1,false);	// I/O Off for Light	// DK
			}

			HorPreGrabNo++;
			pFrame1->pio.SignalOutput(_OPRE_VIS_BUSY_CLEAR);	// BUSY ON
			pFrame1->WriteLog("Signal Send [OPRE_VIS_BUSY_CLEAR-6]");

			if(HorPreGrabNo>=HorGrabNum)
			{
				VerPreGrabNo++;
				HorPreGrabNo=0;
				bPreVisEvenGrab=!bPreVisEvenGrab;
			}

			Insp2.GrabNo++;    //Inlet Grab Count 증가
			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}	// End if : Under Max Grab umber
		else
		{	// DK : Exception
			CString strMsg;
			strMsg.Format( _T("[DEBUG] Invalid Grab Count - Internal(%d), MAX Define(%d)"), Insp2.GrabNo, MAXSHUTNUM);
			pFrame1->WriteLog(strMsg);
		}
	}	// End If : Pre Vision AutoRun Mode
	else	// Pre Vision Manual Mode
	{
		if( ((Insp2.GetOperationMode()==TESTMODE) || (Insp2.GetOperationMode()==CONTINUTESTMODE)) && (pFrame1->AutoTeachDlg.m_bPreEdge == FALSE) )
		{
			//첫번째 그랩일경우
			if(theApp.MarkPkg.bChkPreEdge == TRUE && pFrame1->m_bPreEdgeGrab == FALSE)
			{
				pFrame1->m_bPreEdgeGrab = TRUE;
				InternalImageRead(1);
				return TRUE;
			}

			//// Do Inspection in Manual Mode
			
		}
		Insp2._InletManualInsp();
		
	}


	pFrame1->m_bPreEdgeGrab = FALSE;


	return FALSE;
}


//void Matrox::ProcessofMatrox1()
//{
//	CString strMsg;
//	int PkgCol =theApp.MarkPkg.PkgCol;
//	int PkgRow =theApp.MarkPkg.PkgRow;
//	int NowShut =0;
//	int ShutVerNum =0;
//	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
//	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;
//
//	if(PkgRow <= 0)    PkgRow =1;
//	if(PkgCol <= 0)    PkgCol =1;
//
//	int HorGrabNum =m_TrayColNum/PkgCol;
//	if(m_TrayColNum%PkgCol) HorGrabNum+=1;
//
//	int VerGrabNum =m_TrayRowNum/PkgRow;
//	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;
//
//
//	MbufGet(MilImage1,InspImg[IT_FINAL]);
//
////	Cam0Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET","Offset");
////	Cam0Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN","Gain");
//	Cam0Offset = theApp.MarkPkg.SldFinalOffsetVal;
//	Cam0Gain = theApp.MarkPkg.SldFinalGainVal;	
//
//	EImageBW8 pEOrgGainImg, pEOrgDstImg;
//	pEOrgGainImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
//	pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, InspImg[IT_FINAL], 0);
//	
//	pEOrgDstImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
//	pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, InspImg[IT_FINAL], 0);
//	
//
//	ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam0Gain, Cam0Offset);
//
//	strMsg.Format("[PGM] Final Image Grab : ProcessofMatrox1");
//	OutputDebugString(strMsg);
//
//	if(pFrame1->AutoProc.GetFinAutoMode())    //Auto Mode인 경우 
//	{
//		if(Insp1.GrabNo < MAXSHUTNUM)   
//		{
//			NowShut =Insp1.GrabNo;
//	
//			//ConvertImage(TempInspImg[IT_PRE],1);
//
//			if(Insp1.GrabNo<theApp.MarkPkg.ShutTray-1)
//  			   pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
//
//			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    NowShut =0;
//
//			if(!bFinVisEvenGrab)
//				memcpy(OutStoreImg[NowShut], InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL *IMAGE_Y_SIZE_FINAL);
//            else 
//				memcpy(OutStoreImg[(VerFinGrabNo+1)*HorGrabNum-HorFinGrabNo-1], InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL *IMAGE_Y_SIZE_FINAL);
//			
//
//			if(!bFinVisEvenGrab)  Insp1.AutoRunProc(HorFinGrabNo,VerFinGrabNo);
//			else Insp1.AutoRunProc(HorGrabNum-HorFinGrabNo-1,VerFinGrabNo);
//
//
//			if(Insp1.GrabNo == theApp.MarkPkg.ShutTray-1) 
//			{
//
//				pFrame1->MBoard.Insp1.DataWrite();
//				Sleep(200);
//			    pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
//				m_Fin_EndTray_Check = 1;
//			}
//
//			HorFinGrabNo++;
//			pFrame1->pio.SignalOutput(_OFINAL_VIS_BUSY_CLEAR);
//
//			if(HorFinGrabNo>=HorGrabNum)
//			{
//				VerFinGrabNo++;
//				HorFinGrabNo=0;
//			    bFinVisEvenGrab=!bFinVisEvenGrab;
//            }
//			Insp1.GrabNo++;    
//			strMsg.Format("[PGM] Final shut number : %d!", Insp1.GrabNo);
//			OutputDebugString(strMsg);
//		}
//	}
//
//	else    //Manual Mode 인 경우 
//	{		
//		Insp1._OutletManualInsp();
//	}
//}
//
//
//
//void Matrox::ProcessofMatrox2()
//{
//	CString strMsg;
//	int PkgCol =theApp.MarkPkg.PkgCol;
//	int PkgRow =theApp.MarkPkg.PkgRow;
//	int NowShut =0;
//	int ShutVerNum =0;
//	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
//	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;
//
//	if(PkgRow <= 0)    PkgRow =1;
//	if(PkgCol <= 0)    PkgCol =1;
//
//	int HorGrabNum =m_TrayColNum/PkgCol;
//	if(m_TrayColNum%PkgCol) HorGrabNum+=1;
//
//	int VerGrabNum =m_TrayRowNum/PkgRow;
//	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;
//
//
//
//	MbufGet(MilImage2,InspImg[IT_PRE]);
//
//	//check 20120426 여기 주석. 
//	//주석안하면 프리비전 이미지 위와 우측에 공백이 생김.
//	//이미지 짤림 해결완료----------------------------------------------------------------
///*
//	EImageBW8	m_EBW8OrgImg;
//	EImageBW8	m_EBW8ScaredImg;
//	EImageBW8	m_EBW8DestImg;
//	
//
//
//	
//	m_EBW8ScaredImg.SetImagePtr( IMAGE_X_SIZE_PRE , IMAGE_Y_SIZE_PRE, InspImg[IT_PRE] );
//	
//	float fSrcCenterX = (float)(IMAGE_X_SIZE_PRE / 2);	
//	float fSrcCenterY = (float)(IMAGE_Y_SIZE_PRE / 2);
//	float fDstCenterX = fSrcCenterY;	
//	float fDstCenterY = fSrcCenterX;
//	
//	
//	m_EBW8DestImg.SetSize( IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE );
//
//	ImgScaleRotate( &m_EBW8ScaredImg,fSrcCenterX, fSrcCenterY , fDstCenterX, fDstCenterY, 
//		1.0f, 1.0f, (float)theApp.MarkPkg.RotateImage, &m_EBW8DestImg,0);
//	
//	memcpy( InspImg[IT_PRE], m_EBW8DestImg.GetImagePtr( 0, 0), IMAGE_X_SIZE_FINAL * IMAGE_Y_SIZE_FINAL);
//*/
//	//이미지 짤림 해결완료----------------------------------------------------------------
////
//	strMsg.Format("[PGM] Pre Image Grab : ProcessofMatrox2");
//	OutputDebugString(strMsg);
//
//	EImageBW8	m_EBW8OrgImg;
//	EImageBW8	m_EBW8ScaredImg;
//	EImageBW8	m_EBW8DestImg;
//	
//
//
//	
//	m_EBW8ScaredImg.SetImagePtr( IMAGE_X_SIZE_PRE , IMAGE_Y_SIZE_PRE, InspImg[IT_PRE] );
//	
//	float fSrcCenterX = (float)(IMAGE_X_SIZE_PRE / 2);	
//	float fSrcCenterY = (float)(IMAGE_Y_SIZE_PRE / 2);
//	float fDstCenterX = fSrcCenterX;	
//	float fDstCenterY = fSrcCenterY;
//	
//	
//	m_EBW8DestImg.SetSize( IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE );
//
//	ImgScaleRotate( &m_EBW8ScaredImg,fSrcCenterX, fSrcCenterY , fDstCenterX, fDstCenterY, 
//		1.0f, 1.0f, (float)theApp.MarkPkg.RotateImage, &m_EBW8DestImg,0);
//	
//	memcpy( InspImg[IT_PRE], m_EBW8DestImg.GetImagePtr( 0, 0), IMAGE_X_SIZE_FINAL * IMAGE_Y_SIZE_FINAL);
////
//
//	//Cam1Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET1","Offset1");
//	//Cam1Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN1","Gain1");
//	Cam1Offset = theApp.MarkPkg.SldPreOffsetVal;
//	Cam1Gain   = theApp.MarkPkg.SldPreGainVal;	
//	
//	EImageBW8 pEOrgGainImg, pEOrgDstImg;
//	pEOrgGainImg.SetSize(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE);
//	pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, InspImg[IT_PRE], 0);
//	
//	pEOrgDstImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_PRE);
//	pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, InspImg[IT_PRE], 0);
//	
//	
//	
//
//	//ImgScaleRotate(&pEOrgGainImg, IMAGE_X_SIZE_FINAL/2, IMAGE_Y_SIZE_FINAL/2, IMAGE_X_SIZE_FINAL/2, IMAGE_Y_SIZE_FINAL/2, 1.000f, 1.000f, theApp.MarkPkg.RotateImage, &pEOrgDstImg, 4);
//
//	ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam1Gain, Cam1Offset);
//
//
//// 
//// 	EImageBW8 EBW8Img, EBW8Img2, ERotateImage, ERotateImage2;								// 이비젼 이미지
//// 	EROIBW8 AvrRoi1, AvrRoi2;									// ROI 영역
//// 
//// 	
//// 	AvrRoi1.Attach( &pEOrgDstImg );
//// 	AvrRoi1.SetPlacement( 0, 0, IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE );
//// 	
//// 	
//// 	float fhWidth = float(IMAGE_X_SIZE_PRE/2);
//// 	float fhHeight = float(IMAGE_Y_SIZE_PRE/2);
//// 	ImgScaleRotate(&AvrRoi1, fhWidth, fhHeight/2, fhWidth, fhHeight, 1.000f, 1.000f, (float)theApp.MarkPkg.RotateImage, &pEOrgDstImg, 0);
//// 	
//// 
//// 	
//
//	
//
//	memcpy(Insp2.InspRealImg,InspImg[IT_PRE],IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);
//	
//
//	if(pFrame1->AutoProc.GetPreAutoMode())    //Auto Mode인 경우 
//	{
//		
//		if(Insp2.GrabNo < MAXSHUTNUM)   
//		{
//			NowShut =Insp2.GrabNo;
//		    //MbufGet(MilImage2,InspImg[IT_PRE]);	
//			//ConvertImage(TempInspImg[IT_PRE],1);
//
//			if(Insp2.GrabNo<theApp.MarkPkg.ShutTray-1)
//  			   pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);
//
//			//pFrame1->pio.SignalOutput();
//			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    NowShut =0;
//			//if(!bPreVisEvenGrab)
//			//	memcpy(InStoreImg[NowShut], InspImg[IT_PRE], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
//            //else 
//			//	memcpy(InStoreImg[NowShut+HorGrabNum-HorPreGrabNo-1], InspImg[IT_PRE], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
//
//			if(!bPreVisEvenGrab)
//				memcpy(InStoreImg[NowShut], InspImg[IT_PRE], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
//            else 
//				memcpy(InStoreImg[(VerPreGrabNo+1)*HorGrabNum-HorPreGrabNo-1], InspImg[IT_PRE], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
//						
//
//			if(!bPreVisEvenGrab)  Insp2.AutoRunProc(HorPreGrabNo,VerPreGrabNo);
//			else Insp2.AutoRunProc(HorGrabNum-HorPreGrabNo-1,VerPreGrabNo);
//
//			if(Insp2.GrabNo == theApp.MarkPkg.ShutTray-1) 
//			{
//				OutputDebugString("[PGM] Data Write In");
//				m_Pre_EndTray_Check  = 1;
//				pFrame1->MBoard.Insp2.DataWrite();
//				Sleep(200);
//				OutputDebugString("[PGM] Data Write Out");
//			    pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);
//			}
//
//			HorPreGrabNo++;
//			pFrame1->pio.SignalOutput(_OPRE_VIS_BUSY_CLEAR);
//
//			if(HorPreGrabNo>=HorGrabNum)
//			{
//				VerPreGrabNo++;
//				HorPreGrabNo=0;
//			    bPreVisEvenGrab=!bPreVisEvenGrab;
//            }
//			Insp2.GrabNo++;    //Inlet Grab Count 증가
//
//			strMsg.Format("[PGM] Pre Shut Num : %d, Ver : %d, Hor : %d",Insp2.GrabNo,VerPreGrabNo,HorPreGrabNo);
//			OutputDebugString(strMsg);
//			
//		}
//	}
//
//	else    //Manual Mode 인 경우 
//	{		
//
////		MbufGet(MilImage2,InspImg[IT_PRE]);
//		//ConvertImage(TempInspImg[IT_PRE],1);
//		//memcpy(InspImg[IT_PRE], m_ImageBuffer2[0], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
//		Insp2.InspProcVis();
//	}
//
//
//
//}

/*
BOOL Matrox::MatroxBoardInitial()
{
	if(bNoBoard)
	{
      SizeX1  =IMAGE_X_SIZE_FINAL;
	  SizeX1  =IMAGE_Y_SIZE_FINAL;

	  SizeX2  =IMAGE_X_SIZE_PRE;
	  SizeX2  =IMAGE_Y_SIZE_PRE;
	
	  return FALSE;
	}
	else
	{
			
			////////////////////////////////////
			//  Matrox Digital 0		      //  
			////////////////////////////////////
			//Digital 0 
			int nResult;
			nResult = MappAlloc(M_DEFAULT, &MilApplication); //또는 MappAlloc(M_QUIET, &MilApplication)
			if( nResult == M_NULL )
				return FALSE;

			MappControl(M_ERROR,M_PRINT_DISABLE);

			long nBoardType=0,nBoardCount=0;

			if( Wconfig.nGrabber == GRABBER_METEOR2 )
				nResult = MsysAlloc(M_SYSTEM_METEOR_II, M_DEV0, M_COMPLETE, &MilSystem2);
			else
				nResult = MsysAlloc(M_SYSTEM_SOLIOS, M_DEV0, M_COMPLETE, &MilSystem2);
			
			if( nResult == M_NULL )
				return FALSE;

			nResult = MsysInquire(MilSystem2, M_DIGITIZER_NUM, &NumberOfDigitizer2); 

			if( nResult == M_NULL )
			{
				AfxMessageBox("Matrox Initial Fail : NumberOfDigitizer2");
				return FALSE;
			}

			if(NumberOfDigitizer2)
			{
				if( Wconfig.nGrabber == GRABBER_METEOR2 )
					nResult = MdigAlloc(MilSystem2,M_DEV0,"C:\\HitvWork\\HR70A2.dcf" , M_DEFAULT, &MilDigitizer2); //
				else
					nResult = MdigAlloc(MilSystem2,M_DEV0,"C:\\HitvWork\\STC-CL500_1.dcf" , M_DEFAULT, &MilDigitizer2); //

				if( nResult == M_NULL )
				{
					AfxMessageBox("Matrox Initial Fail : HR70A2.dcf");
					return FALSE;
				}
	
				nResult = MdigInquire(MilDigitizer2, M_SIZE_X, &DigSizeX2);
				nResult = MdigInquire(MilDigitizer2, M_SIZE_Y, &DigSizeY2);
				nResult = MdigInquire(MilDigitizer2, M_SIZE_BAND, &Band2);

				if( nResult == M_NULL )
				{
					AfxMessageBox("Matrox Initial Fail : Image Size2");
					return FALSE;
				}

				if(DigSizeX2 > M_DEF_IMAGE_SIZE_X_MAX)
					DigSizeX2 = M_DEF_IMAGE_SIZE_X_MAX;
				if(DigSizeY2 > M_DEF_IMAGE_SIZE_Y_MAX)
					DigSizeY2 = M_DEF_IMAGE_SIZE_Y_MAX;
			}
			else //디지타이저가 없다면 최소한으로 할당해둔다.
			{	
				AfxMessageBox("Matrox Board is not Initial");
				SizeX2 = M_DEF_IMAGE_SIZE_X_MIN;
				SizeY2 = M_DEF_IMAGE_SIZE_Y_MIN;
				Band2  = M_DEF_IMAGE_NUMBANDS_MIN;
			}	

			if( Wconfig.nGrabber == GRABBER_METEOR2 )
			{
				nResult = MsysAlloc(M_SYSTEM_METEOR_II, M_DEV1, M_COMPLETE, &MilSystem1);//현재 보드가 Meteor2다
				if( nResult == M_NULL )
				{
					AfxMessageBox("Matrox Initial Fail : MilSystem1");
					return FALSE;
				}

				nResult = MsysInquire(MilSystem1, M_DIGITIZER_NUM, &NumberOfDigitizer1); 
				if( nResult == M_NULL )
				{
					AfxMessageBox("Matrox Initial Fail : NumberOfDigitizer1");
					return FALSE;
				}

			}
			else
				nResult = MsysInquire(MilSystem2, M_DIGITIZER_NUM, &NumberOfDigitizer1); 
			
			if(NumberOfDigitizer1)
			{
				
			if( Wconfig.nGrabber == GRABBER_METEOR2 )
				nResult = MdigAlloc(MilSystem1,M_DEV1,"C:\\HitvWork\\HR70A1.dcf" , M_DEFAULT, &MilDigitizer1); //
			else
				nResult = MdigAlloc(MilSystem2,M_DEV1,"C:\\HitvWork\\STC-CL500_0.dcf" , M_DEFAULT, &MilDigitizer1); //
				
				nResult = MdigInquire(MilDigitizer1, M_SIZE_X, &DigSizeX1);
				nResult = MdigInquire(MilDigitizer1, M_SIZE_Y, &DigSizeY1);
				nResult = MdigInquire(MilDigitizer1, M_SIZE_BAND, &Band1);

				if( nResult == M_NULL )
				{
					AfxMessageBox("Matrox Initial Fail : Image Size1");
					return FALSE;
				}

				
				if(DigSizeX1 > M_DEF_IMAGE_SIZE_X_MAX)
					DigSizeX1 = M_DEF_IMAGE_SIZE_X_MAX;
				if(DigSizeY1 > M_DEF_IMAGE_SIZE_Y_MAX)
					DigSizeY1 = M_DEF_IMAGE_SIZE_Y_MAX;
			}
			else //디지타이저가 없다면 최소한으로 할당해둔다.
			{	
				AfxMessageBox("Matrox Board is not Initial");
				SizeX1 = M_DEF_IMAGE_SIZE_X_MIN;
				SizeY1 = M_DEF_IMAGE_SIZE_Y_MIN;
				Band1  = M_DEF_IMAGE_NUMBANDS_MIN;
			}	
			//Mark
			MdigControl(MilDigitizer1,M_GRAB_MODE, M_ASYNCHRONOUS);
			MdigControl(MilDigitizer1,M_GRAB_EXPOSURE_SOURCE +M_TIMER1,M_SOFTWARE);
			//Inlet
			MdigControl(MilDigitizer2,M_GRAB_MODE, M_ASYNCHRONOUS);
			MdigControl(MilDigitizer2,M_GRAB_EXPOSURE_SOURCE +M_TIMER1,M_SOFTWARE);
	}

	return TRUE;
}
*/



BOOL Matrox::MatroxBoardInitial()
{

#ifdef _DEBUG
	if(IDYES == AfxMessageBox("NoBoard Mode?", MB_YESNO))
	{
		// OK Action
		bNoBoard = TRUE;

	}
#endif

	if(bNoBoard)
	{
		SizeX1  =IMAGE_X_SIZE_FINAL;
		SizeX1  =IMAGE_Y_SIZE_FINAL;
		
		SizeX2  =IMAGE_X_SIZE_PRE;
		SizeX2  =IMAGE_Y_SIZE_PRE;
		
	}
	else
	{
		////////////////////////////////////
		//  Matrox Digital 0  - Ball      //  
		////////////////////////////////////
		//Digital 0 
		long nResult = M_NULL;
		nResult = MappAlloc(M_DEFAULT, &MilApplication); //또는 MappAlloc(M_QUIET, &MilApplication)
		if( nResult == M_NULL )
			return FALSE;

		nResult = MsysAlloc(M_DEFAULT, MIL_TEXT("dmiltcp://localhost/M_SYSTEM_SOLIOS"), M_DEV0, M_DEFAULT, &MilSystem2);//현재 보드가 Meteor2다
		if( nResult == M_NULL )
			return FALSE; 

		nResult = MsysInquire(MilSystem2, M_DIGITIZER_NUM, &NumberOfDigitizer2);
		if( nResult == M_NULL )
			return FALSE;
		nResult = MsysInquire(MilSystem2, M_DIGITIZER_NUM, &NumberOfDigitizer1); 
		if( nResult == M_NULL )
			return FALSE;
		
		if(NumberOfDigitizer2)
		{
			MdigAlloc(MilSystem2,0,"C:\\HitvWork\\STC-CL500E_Continous.dcf" , M_DEFAULT, &MilDigitizer2); //
			MdigInquire(MilDigitizer2, M_SIZE_X, &DigSizeX2);
			MdigInquire(MilDigitizer2, M_SIZE_Y, &DigSizeY2);
			MdigInquire(MilDigitizer2, M_SIZE_BAND, &Band2);

			if(DigSizeX2 > M_DEF_IMAGE_SIZE_X_MAX)
				DigSizeX2 = M_DEF_IMAGE_SIZE_X_MAX;
			if(DigSizeY2 > M_DEF_IMAGE_SIZE_Y_MAX)
				DigSizeY2 = M_DEF_IMAGE_SIZE_Y_MAX;
		}
		else //디지타이저가 없다면 최소한으로 할당해둔다.
		{	
			AfxMessageBox(" Matrox Board1 is not Initial");
			SizeX2 = M_DEF_IMAGE_SIZE_X_MIN;
			SizeY2 = M_DEF_IMAGE_SIZE_Y_MIN;
			Band2  = M_DEF_IMAGE_NUMBANDS_MIN;
			return FALSE;
		}

		if(NumberOfDigitizer1)
		{
			MdigAlloc(MilSystem2,1,"C:\\HitvWork\\STC-CL500E_Continous-1.dcf" , M_DEFAULT, &MilDigitizer1); //
			MdigInquire(MilDigitizer1, M_SIZE_X, &DigSizeX1);
			MdigInquire(MilDigitizer1, M_SIZE_Y, &DigSizeY1);
			MdigInquire(MilDigitizer1, M_SIZE_BAND, &Band1);

			if(DigSizeX1 > M_DEF_IMAGE_SIZE_X_MAX)
				DigSizeX1 = M_DEF_IMAGE_SIZE_X_MAX;
			if(DigSizeY1 > M_DEF_IMAGE_SIZE_Y_MAX)
				DigSizeY1 = M_DEF_IMAGE_SIZE_Y_MAX;
		}
		else
		{
			AfxMessageBox(" Board is not Initial - final");
			SizeX1 = M_DEF_IMAGE_SIZE_X_MIN;
			SizeY1 = M_DEF_IMAGE_SIZE_Y_MIN;
			Band1  = M_DEF_IMAGE_NUMBANDS_MIN;
		}
		
		//Mark
		MdigControl(MilDigitizer1,M_GRAB_MODE, M_ASYNCHRONOUS);
		MdigControl(MilDigitizer1,M_GRAB_EXPOSURE_SOURCE +M_TIMER1,M_SOFTWARE);
		//Inlet
		MdigControl(MilDigitizer2,M_GRAB_MODE, M_ASYNCHRONOUS);
		MdigControl(MilDigitizer2,M_GRAB_EXPOSURE_SOURCE +M_TIMER1,M_SOFTWARE);
	}
	
	return TRUE;
}

void Matrox::FrameInit()
{


}
void Matrox::Init()
{

	//if( FALSE == MatroxBoardInitial() )
	//{
	//	Wconfig.nGrabber = GRABBER_NONE;
	//	bNoBoard = true;
	//}
	//else
	//{
	//	if( Wconfig.nGrabber == GRABBER_METEOR2 )
	//		pFrame1->WriteLog("Grabber : Meteor2 Initial OK");
	//	else
	//		pFrame1->WriteLog("Grabber : Solios Initial OK");
	//}

	m_pPalette = NULL;
	MatroxBoardInitial();
	Insp1.Init();
	Insp2.Init();
	CreateDisplayPalette();
	BitmapInitial1();
	BitmapInitial2();
 
 	InspImg[IT_FINAL]		=new BYTE[ IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL ];
	InspImg[IT_FINAL_EDGE]	=new BYTE[ IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL ];
	InspImg[IT_FINAL_CRACK] =new BYTE[ IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL ];
	///////////////////////////////////////////////////////////////////////////
	InspImg[IT_PRE]			=new BYTE[ IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE ];
	InspImg[IT_PRE_EDGE]	=new BYTE[ IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE ];
 	
 	memset(InspImg[IT_FINAL],			0,	 IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	memset(InspImg[IT_FINAL_EDGE],		100, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	memset(InspImg[IT_FINAL_CRACK],		200, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	///////////////////////////////////////////////////////////////////////////
 	memset(InspImg[IT_PRE],				0,	 IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);
 	memset(InspImg[IT_PRE_EDGE],		150, IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);
 	
 	StoreImg[IT_FINAL] =new BYTE*[MAXSHUTNUM];
     for(int i = 0 ; i<MAXSHUTNUM; i++ )
 	{
 		StoreImg[IT_FINAL][i] =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
 	}
	 StoreImg[IT_FINAL_EDGE] =new BYTE*[MAXSHUTNUM];
	 for(int i = 0 ; i<MAXSHUTNUM; i++ )
	 {
		 StoreImg[IT_FINAL_EDGE][i] =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	 }
	 StoreImg[IT_FINAL_CRACK] =new BYTE*[MAXSHUTNUM];
	 for(int i = 0 ; i<MAXSHUTNUM; i++ )
	 {
		 StoreImg[IT_FINAL_CRACK][i] =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	 }
 
	//
 	StoreImg[IT_PRE] =new BYTE*[MAXSHUTNUM];
     for(int i = 0 ; i<MAXSHUTNUM; i++ )
 	{
 		StoreImg[IT_PRE][i] =new BYTE[IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE];
 	}

	 StoreImg[IT_PRE_EDGE] =new BYTE*[MAXSHUTNUM];
     for(int i = 0 ; i<MAXSHUTNUM; i++ )
 	{
 		StoreImg[IT_PRE_EDGE][i] =new BYTE[IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE];
 	}





    //Digital 0 - Mark
	if(!bNoBoard)
	{
		MdigHookFunction(MilDigitizer1, M_GRAB_START, GrabFrame1, NULL);
		MdigHookFunction(MilDigitizer1, M_GRAB_END,   GrabFrame1, NULL);
	//Digital 1  - Inlet
		MdigHookFunction(MilDigitizer2, M_GRAB_START, GrabFrame2, NULL);
		MdigHookFunction(MilDigitizer2, M_GRAB_END,	  GrabFrame2, NULL);
	}

	//if( Wconfig.nGrabber == GRABBER_METEOR2 )
	//{
	//	Cam0Exposure=GetProfDbl("C:\\HitvWork\\Exposure.ini","CAM0EXP","Cam0Exp");
	//	Cam1Exposure=GetProfDbl("C:\\HitvWork\\Exposure.ini","CAM1EXP","Cam1Exp");
	//	
	//	Cam0Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET","Offset");
	//	Cam0Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN","Gain");
	//	
	//	Cam1Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET1","Offset1");
	//	Cam1Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN1","Gain1");
	//	MdigControl(MilDigitizer1,M_GRAB_EXPOSURE_TIME,(int)Cam0Exposure);
	//	MdigControl(MilDigitizer2,M_GRAB_EXPOSURE_TIME,(int)Cam1Exposure);
	//}

}


void Matrox::FreeBoardMemory()
{
////////////////////////// Check Memory Leak :: 260206 kms
#ifdef _DEBUG
	#define _CRTDBG_MAP_ALLOC
	#include <crtdbg.h>
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	if(m_pPalette != NULL)    			delete m_pPalette;
	m_pPalette =NULL;
	
	if(InspImg[IT_FINAL] != NULL)		delete[] InspImg[IT_FINAL];
	InspImg[IT_FINAL] =NULL;

	if(InspImg[IT_PRE] != NULL)			delete[] InspImg[IT_PRE];
	InspImg[IT_PRE] =NULL;

	if(InspImg[IT_PRE_EDGE] != NULL)	delete[] InspImg[IT_PRE_EDGE];
	InspImg[IT_PRE_EDGE] =NULL;

	if(InspImg[IT_FINAL_EDGE] != NULL)	delete[] InspImg[IT_FINAL_EDGE];
	InspImg[IT_FINAL_EDGE] =NULL;

	if(InspImg[IT_FINAL_CRACK] != NULL)	delete[] InspImg[IT_FINAL_CRACK];
	InspImg[IT_FINAL_CRACK] =NULL;

// 	if(NBRebxImg  != NULL)
// 	{
// 		delete[] NBRebxImg;
// 		NBRebxImg =NULL;
// 	}
	

	for( int j=0; j<IT_MAX; ++j )
	{
		for(int i=0; i<MAXSHUTNUM; i++)
		{
			delete[] StoreImg[j][i];
		}

		delete[] StoreImg[j];
		StoreImg[j] =NULL;
	}

// 	if(!bNoBoard)
// 	{
// 	 MdigHookFunction(MilDigitizer1, M_GRAB_START+M_UNHOOK ,GrabFrame1, NULL);
// 	 MdigHookFunction(MilDigitizer1, M_GRAB_END+M_UNHOOK   ,GrabFrame1, NULL);
// 
// 	 MdigHookFunction(MilDigitizer2, M_GRAB_START+M_UNHOOK ,GrabFrame2, NULL);
// 	 MdigHookFunction(MilDigitizer2, M_GRAB_END+M_UNHOOK   ,GrabFrame2, NULL);
// 
// 	 MdigFree(MilDigitizer1);
// 	 MdigFree(MilDigitizer2);
// 	 ///////////////////////////////
// 	 MbufFree(MilImage1);
// 	 MbufFree(MilImage2);

/*
#ifndef SOLIOS_M
	 MsysFree(MilSystem1);
#endif
*/
// 	if( Wconfig.nGrabber == GRABBER_METEOR2 )
// 		MsysFree(MilSystem1);
// 		
// 	MsysFree(MilSystem2);
// 
// 	 
// 	 MappFree(MilApplication);
// 	}

}

void Matrox::AllSystemGrab()
{

}



void Matrox::Grab(int cam, int OperationMode)
{
	switch(cam)
	{
    case CN_FINAL:
		Insp1.SetOperationMode(OperationMode);
		break;
		
	case CN_PRE:
		Insp2.SetOperationMode(OperationMode);
		break;
		
	default:
		break;
		
	}
//	if( OperationMode != LIVEMODE)
		InternalImageRead(cam);

	//else
	//{
	//	if(cam == MARK)
	//		pFrame1->FinLiveIs = TRUE;
	//	else if( cam == INLET)
	//		pFrame1->PreLiveIs = TRUE;
	//}
}

void Matrox::Live(int cam)
{
	switch(cam)
	{
	case CN_FINAL:
		Insp1.SetOperationMode(LIVEMODE);
		break;
	case CN_PRE:
		Insp2.SetOperationMode(LIVEMODE);
		break;
	default:
		break;
	}

	pFrame1->IoInface.HitIOLightOnOff(cam, true);
}


void Matrox:: InternalImageRead(int cam)
{
    switch(cam)
	{
	   case CN_FINAL:    //Outlet Channel Active
		   if(!bNoBoard || (Insp1.GetOperationMode() == LIVEMODE))    //Use Board
		   {
// 			   if(Insp1.GetOperationMode() == LIVEMODE)
// 			   {
// 				   pFrame1->GigeCam.Live(MARK);
// 				   return;
// 			   }

			    //pFrame1->IoInface.LightOnOff(0,true);
			   //pFrame1->IoInface.HitIOLightOnOff(0,true);
			   pFrame1->IoInface.AZIOLightOnOff(0,true);	
 				if(pFrame1->m_nFinGrabType == Grab_Edge)
				{
					//	pFrame1->WriteLog("Grab_Edge");
					Sleep(10);
				}
				else if( pFrame1->m_nFinGrabType == Grab_Default)
				{
					//	pFrame1->WriteLog("Grab_Default");
					if(theApp.MarkPkg.bChkFinEdge == TRUE)
						Sleep(10);
					else
						Sleep(10);
				}
				else if( pFrame1->m_nFinGrabType == Grab_Crack)
				{
					//	pFrame1->WriteLog("Grab_Crack");
					Sleep(10);
				}
//				pFrame1->GigeCam.Grab(MARK);
				MdigGrab(MilDigitizer1,MilImage1);
				MdigControl(MilDigitizer1,M_GRAB_EXPOSURE + M_TIMER1 ,M_ACTIVATE);
		   }
		   else    //No Board(Virtual Auto Mode)
		   {
			   if(pFrame1->AutoProc.GetFinAutoMode())    //Auto Mode 이면
			   {
				   VirtualMultiCallBack1();    //Virtual 함수 호출 
			   }
			   else
			   {
//				   if( Insp1.GetOperationMode() == LIVEMODE 
//					   || Insp1.GetOperationMode() == CONTINUTESTMODE
//					   || Insp1.GetOperationMode() == (-1) )
//				   pFrame1->IoInface.HitIOLightOnOff(0,true);

				   Insp1._OutletManualInsp();
			   }
		   }
		   break;
		   

	   case CN_PRE:    //Inlet Channel Active ( Pre Vision )
		   if(!bNoBoard || (Insp2.GetOperationMode() == LIVEMODE))
		   {
			    //pFrame1->IoInface.LightOnOff(1,true);
// 			   if(Insp2.GetOperationMode() == LIVEMODE)
// 			   {
// 				   pFrame1->GigeCam.Live(INLET);
// 				   return;
// 			   }
			   //pFrame1->IoInface.HitIOLightOnOff(1,true);
			   pFrame1->IoInface.AZIOLightOnOff(1,true);
				if(pFrame1->m_bPreEdgeGrab == TRUE)
				{
					Sleep(5);
				}
				else
					Sleep(35);
//				pFrame1->GigeCam.Grab(INLET);
				MdigGrab(MilDigitizer2,MilImage2);
				MdigControl(MilDigitizer2,M_GRAB_EXPOSURE + M_TIMER1 ,M_ACTIVATE);	//strobe
		   }
		   else
		   {
			   if(pFrame1->AutoProc.GetPreAutoMode())	// AutoRun Mode
			   {				   
				   VirtualMultiCallBack2();		  
			   }
			   else		// Manual Mode
			   {
				   Insp2._InletManualInsp();
			   }
		   }

		   break;

	   default:
		   break;
	}
}



void Matrox::BitmapInitial1()
{

	m_width1=IMAGE_X_SIZE_FINAL;
	m_height1=IMAGE_Y_SIZE_FINAL;
	m_band1=1;
	//if(!bNoBoard)
	//{

//#ifndef SOLIOS_M
//		MbufAllocColor(MilSystem1, m_band1,m_width1,m_height1,
//               8L+M_UNSIGNED, M_IMAGE+M_GRAB+M_DISP, &MilImage1);
//#else
//		MbufAllocColor(MilSystem2, m_band1,m_width1,m_height1,
//               8L+M_UNSIGNED, M_IMAGE+M_GRAB+M_DISP, &MilImage1);
//#endif

		//if( Wconfig.nGrabber == GRABBER_METEOR2 )		
		//	MbufAllocColor(MilSystem1, m_band1,m_width1,m_height1,8L+M_UNSIGNED, M_IMAGE+M_GRAB+M_DISP, &MilImage1);
		//else
		//	MbufAllocColor(MilSystem2, m_band1,m_width1,m_height1,8L+M_UNSIGNED, M_IMAGE+M_GRAB+M_DISP, &MilImage1);


//		MbufClear(MilImage1, 0x0);      
//	}

	if(!bNoBoard)
	{
		MbufAllocColor(MilSystem2, m_band1,m_width1,m_height1,
               8L+M_UNSIGNED, M_IMAGE+M_GRAB+M_DISP, &MilImage1);
		MbufClear(MilImage1, 0x0);      
	}
	
	DWORD       dwSizeImage1;
    dwSizeImage1 = m_height1 * (DWORD)(m_width1 * m_band1);
	if (m_band1 == 1)
		m_himage[0]= (HDIB)GlobalAlloc(GHND, sizeof(BITMAPINFOHEADER) + dwSizeImage1 + IMAGE_X_SIZE_FINAL);
	else
		m_himage[0] = (HDIB)GlobalAlloc(GHND, sizeof(BITMAPINFOHEADER) + dwSizeImage1);

	LPSTR lpDIBits1 = (LPSTR)GlobalLock(m_himage[0]);

	lpbi1 = (LPBITMAPINFOHEADER)lpDIBits1;
	lpbi1->biSize            = sizeof(BITMAPINFOHEADER) ;
    lpbi1->biWidth           = m_width1;
    lpbi1->biHeight          = -m_height1;
    lpbi1->biSizeImage       = dwSizeImage1;
    
	lpbi1->biPlanes          = 1;
    lpbi1->biBitCount        = m_band1 * 8;
    lpbi1->biCompression     = BI_RGB ;
    lpbi1->biXPelsPerMeter   = 0 ;
    lpbi1->biYPelsPerMeter   = 0 ;
    lpbi1->biClrUsed         = 0 ;
    lpbi1->biClrImportant    = 0 ;
	
	
	BYTE *lpPal1 = (BYTE *) lpbi1;
	if (lpbi1->biBitCount == 8)
	{
		lpbi1->biClrUsed = 256;
		DWORD offDest1 = sizeof(BITMAPINFOHEADER);
		for(int i = 0; i < 256; i++)
		{
			lpPal1[offDest1++] = (BYTE)i;
			lpPal1[offDest1++] = (BYTE)i;
			lpPal1[offDest1++] = (BYTE)i;
			lpPal1[offDest1++] = 0x00;
		}                  
	}

	GlobalUnlock(m_himage[0]);
}

void Matrox::BitmapInitial2()
{
	m_width2=IMAGE_X_SIZE_PRE;
	m_height2=IMAGE_Y_SIZE_PRE;
	m_band2=1;
	
	
	if(!bNoBoard)
	{
		MbufAllocColor(MilSystem2, m_band2,m_width2,m_height2,
			8L+M_UNSIGNED, M_IMAGE+M_GRAB+M_DISP, &MilImage2);


		MbufClear(MilImage2, 0x0);            

	}
	
	
	DWORD       dwSizeImage2;
    dwSizeImage2 = m_height2 * (DWORD)(m_width2 * m_band2);
	if (m_band2 == 1)
		m_himage[1]= (HDIB)GlobalAlloc(GHND, sizeof(BITMAPINFOHEADER)  + dwSizeImage2 + IMAGE_X_SIZE_FINAL);
	else
		m_himage[1] = (HDIB)GlobalAlloc(GHND, sizeof(BITMAPINFOHEADER) + dwSizeImage2);

	LPSTR lpDIBits2 = (LPSTR)GlobalLock(m_himage[1]);

	lpbi2= (LPBITMAPINFOHEADER)lpDIBits2;
	lpbi2->biSize            = sizeof(BITMAPINFOHEADER) ;
    lpbi2->biWidth           = m_width2;
    lpbi2->biHeight          = -m_height2;
    lpbi2->biSizeImage       = dwSizeImage2;
    
	lpbi2->biPlanes          = 1;
    lpbi2->biBitCount        = m_band2 * 8;
    lpbi2->biCompression     = BI_RGB ;
    lpbi2->biXPelsPerMeter   = 0 ;
    lpbi2->biYPelsPerMeter   = 0 ;
    lpbi2->biClrUsed         = 0 ;
    lpbi2->biClrImportant    = 0 ;
	
	
	BYTE *lpPal1 = (BYTE *) lpbi2;
	if (lpbi2->biBitCount == 8)
	{
		lpbi2->biClrUsed = 256;
		DWORD offDest1 = sizeof(BITMAPINFOHEADER);
		for(int i = 0; i < 256; i++)
		{
			lpPal1[offDest1++] = (BYTE)i;
			lpPal1[offDest1++] = (BYTE)i;
			lpPal1[offDest1++] = (BYTE)i;
			lpPal1[offDest1++] = 0x00;
		}                  
	}
	GlobalUnlock(m_himage[1]);
	//UpdateAllViews(NULL, 1);
}
//void Matrox::BitmapInitial1()
//{
//
//	// ------------------------------------------------------------------------
//	// Domino: Initialize Bitmap Info Header
//	// ------------------------------------------------------------------------
//	DWORD         dwBitmapInfoSize;
//	DWORD         dwLoopI;
//	UINT16       *pun16PalColorIndex;
//
//	// Create bitmap info structure for a full frame image
//	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
//	m_pBitmapInfo1      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];
//
//	m_pBitmapInfo1->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
//	m_pBitmapInfo1->bmiHeader.biPlanes        = 1;
//	m_pBitmapInfo1->bmiHeader.biBitCount      = 8;
//	m_pBitmapInfo1->bmiHeader.biCompression   = BI_RGB;
//	m_pBitmapInfo1->bmiHeader.biXPelsPerMeter = 0;
//	m_pBitmapInfo1->bmiHeader.biYPelsPerMeter = 0;
//	m_pBitmapInfo1->bmiHeader.biClrUsed       = 0;
//	m_pBitmapInfo1->bmiHeader.biClrImportant  = 0;
//
//	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo1->bmiColors[0];
//	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
//	{
//		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
//	}
//
//	m_pBitmapInfo1->bmiHeader.biWidth     = IMAGE_X_SIZE_FINAL;
//	m_pBitmapInfo1->bmiHeader.biHeight    = -(INT32)IMAGE_Y_SIZE_FINAL;
//	m_pBitmapInfo1->bmiHeader.biSizeImage = IMAGE_X_SIZE_FINAL * IMAGE_Y_SIZE_FINAL;
//	//UpdateAllViews(NULL, 1);
//}

//void Matrox::BitmapInitial2()
//{
//
//	// ------------------------------------------------------------------------
//	// Domino: Initialize Bitmap Info Header
//	// ------------------------------------------------------------------------
//	DWORD         dwBitmapInfoSize;
//	DWORD         dwLoopI;
//	UINT16       *pun16PalColorIndex;
//
//	// Create bitmap info structure for a full frame image
//	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
//	m_pBitmapInfo2      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];
//
//	m_pBitmapInfo2->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
//	m_pBitmapInfo2->bmiHeader.biPlanes        = 1;
//	m_pBitmapInfo2->bmiHeader.biBitCount      = 8;
//	m_pBitmapInfo2->bmiHeader.biCompression   = BI_RGB;
//	m_pBitmapInfo2->bmiHeader.biXPelsPerMeter = 0;
//	m_pBitmapInfo2->bmiHeader.biYPelsPerMeter = 0;
//	m_pBitmapInfo2->bmiHeader.biClrUsed       = 0;
//	m_pBitmapInfo2->bmiHeader.biClrImportant  = 0;
//
//	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo2->bmiColors[0];
//	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
//	{
//		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
//	}
//
//	m_pBitmapInfo2->bmiHeader.biWidth     = IMAGE_X_SIZE_PRE;
//	m_pBitmapInfo2->bmiHeader.biHeight    = -(INT32)IMAGE_Y_SIZE_PRE;
//	m_pBitmapInfo2->bmiHeader.biSizeImage = IMAGE_X_SIZE_PRE * IMAGE_Y_SIZE_PRE;
//	//UpdateAllViews(NULL, 1);
//}

CPalette* Matrox::SetPalette(CPalette* pPalette)
{
	// CG: This function was added by the Palette Support component

	// Call this function when the palette changes.  It will
	// realize the palette in the foreground to cause the screen
	// to repaint correctly.  All calls to CDC::SelectPalette in
	// painting code should select palettes in the background.

	CPalette* pOldPalette = m_pPalette;
	m_pPalette = pPalette;
	OnQueryNewPalette();
	return pOldPalette;
}

void Matrox::CreateDisplayPalette()
{
//	UINT32 i;
	PLOGPALETTE logPalette;

	// Create the palette objects
	m_pPalette = new CPalette();

	// Create & fill a palette descriptor
	logPalette = (PLOGPALETTE)_alloca(sizeof(LOGPALETTE) + 256*sizeof(PALETTEENTRY));

	// Fill
	logPalette->palNumEntries = 256;
	logPalette->palVersion = 0x300;		// version number defined by Windows (must be 0x300)

	for (int i = 0 ; i < 256 ; i++) 
	{
		logPalette->palPalEntry[i].peRed = (BYTE)i;
		logPalette->palPalEntry[i].peGreen = (BYTE)i;
		logPalette->palPalEntry[i].peBlue = (BYTE)i;
		logPalette->palPalEntry[i].peFlags = NULL;
	}

	// Create the standard application palette
	m_pPalette->CreatePalette(logPalette);

	OutputDebugString("[PGM] Matrox::CreateDisplayPalette()");

}

CPalette* Matrox::GetPalette()
{
  // ------------------------------------------------------------------------
  // Domino : Return the palette pointer 
  // ------------------------------------------------------------------------
  return m_pPalette;
}


void Matrox::VirtualMultiCallBack1()
{
	pFrame1->DebugDlg.Trace("CallBack OK^^/)");
	CString strMsg;
	int PkgCol =theApp.MarkPkg.PkgCol;
	int PkgRow =theApp.MarkPkg.PkgRow;
	int NowShut =0;
	int ShutVerNum =0;
	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum =m_TrayColNum/PkgCol;
	if(m_TrayColNum%PkgCol) HorGrabNum+=1;

	int VerGrabNum =m_TrayRowNum/PkgRow;
	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;


	if(pFrame1->AutoProc.GetFinAutoMode())    //Auto Mode인 경우 
	{
		if(Insp1.GrabNo < MAXSHUTNUM)   
		{
			NowShut =Insp1.GrabNo;
			//MbufGet(MilImage2,TempInspImg[IT_PRE]);
			//ConvertImage(TempInspImg[IT_PRE],1);
			pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    NowShut =0;
		
			if(!bFinVisEvenGrab)
				memcpy(StoreImg[IT_FINAL][NowShut], InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL *IMAGE_Y_SIZE_FINAL);
            else 
				memcpy(StoreImg[IT_FINAL][(VerFinGrabNo+1)*HorGrabNum-HorFinGrabNo-1], InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL *IMAGE_Y_SIZE_FINAL);


			

			if(!bFinVisEvenGrab)  Insp1._OutletAutoInsp(HorFinGrabNo,VerFinGrabNo);
			else Insp1._OutletAutoInsp(HorGrabNum-HorFinGrabNo-1,VerFinGrabNo);
			HorFinGrabNo++;
			pFrame1->pio.SignalOutput(_OFINAL_VIS_BUSY_CLEAR);

			if(HorFinGrabNo>=HorGrabNum)
			{
				VerFinGrabNo++;
				HorFinGrabNo=0;
			    bFinVisEvenGrab=!bFinVisEvenGrab;
            }
			Insp1.GrabNo++;    //Inlet Grab Count 증가
			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}

	else    //Manual Mode 인 경우 
	{		


		Insp1._OutletManualInsp();
	}


}

void Matrox::VirtualMultiCallBack2()
{
	pFrame1->DebugDlg.Trace("CallBack OK^^/)");		// Kill You !!!
	CString strMsg;
	int PkgCol =theApp.MarkPkg.PkgCol;
	int PkgRow =theApp.MarkPkg.PkgRow;
	int NowShut =0;
	int ShutVerNum =0;
	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum =m_TrayColNum/PkgCol;
	if(m_TrayColNum%PkgCol) HorGrabNum+=1;

	int VerGrabNum =m_TrayRowNum/PkgRow;
	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;


	if(pFrame1->AutoProc.GetPreAutoMode())    //Auto Mode인 경우 
	{
		if(Insp2.GrabNo < MAXSHUTNUM)   
		{
			NowShut =Insp2.GrabNo;
			//MbufGet(MilImage2,TempInspImg[IT_PRE]);
			//ConvertImage(TempInspImg[IT_PRE],1);
			pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);	// END ON

			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )
				NowShut =0;

			// Copy Image Buffer for Store in Memory
			if(!bPreVisEvenGrab)
				memcpy(StoreImg[IT_PRE][NowShut], InspImg[IT_PRE], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
            else 
				memcpy(StoreImg[IT_PRE][(VerPreGrabNo+1)*HorGrabNum-HorPreGrabNo-1], InspImg[IT_PRE], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
			

			if(!bPreVisEvenGrab)
				Insp2._InletAutoInsp(HorPreGrabNo,VerPreGrabNo);
			else
				Insp2._InletAutoInsp(HorGrabNum-HorPreGrabNo-1,VerPreGrabNo);


			HorPreGrabNo++;
			pFrame1->pio.SignalOutput(_OPRE_VIS_BUSY_CLEAR);

			if(HorPreGrabNo>=HorGrabNum)
			{
				VerPreGrabNo++;
				HorPreGrabNo=0;
			    bPreVisEvenGrab=!bPreVisEvenGrab;
            }
			Insp2.GrabNo++;    //Inlet Grab Count 증가
			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}

	else    //Manual Mode 인 경우 
	{		

		//MbufGet(MilImage2,TempInspImg[IT_PRE]);
		//ConvertImage(TempInspImg[IT_PRE],1);
		//memcpy(InspImg[IT_PRE], m_ImageBuffer2[0], IMAGE_X_SIZE_PRE *IMAGE_Y_SIZE_PRE);
		Insp2._InletManualInsp();
	}


}


void Matrox::ConvertImage(BYTE* OrgImg,int cam)
{
//    register int i;
	register int j;
	int WIDTH, HEIGHT;
	

	if(cam==0)
	{
		WIDTH  =IMAGE_Y_SIZE_FINAL;
	    HEIGHT =IMAGE_X_SIZE_FINAL;

		for(j=HEIGHT-1; j>=0; j--)
		{
			for(int i=0; i<WIDTH; i++)
			 InspImg[IT_FINAL][j +i * IMAGE_X_SIZE_FINAL] =OrgImg[i +j * WIDTH];
		}
	}

	else if(cam==1)
	{
		WIDTH  =IMAGE_Y_SIZE_PRE;
	    HEIGHT =IMAGE_X_SIZE_PRE;
		for(j=HEIGHT-1; j>=0; j--)
		{
			for(int i=0; i<WIDTH; i++)
			 InspImg[IT_PRE][j +i * IMAGE_X_SIZE_PRE] =OrgImg[i +j * WIDTH];
		}
	}
}


