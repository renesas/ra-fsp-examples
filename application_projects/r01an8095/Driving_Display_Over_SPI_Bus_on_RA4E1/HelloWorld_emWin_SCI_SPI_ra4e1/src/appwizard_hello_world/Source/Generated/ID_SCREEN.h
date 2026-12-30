/*********************************************************************
*                     SEGGER Microcontroller GmbH                    *
*        Solutions for real time microcontroller applications        *
**********************************************************************
*                                                                    *
*        (c) 1996 - 2025  SEGGER Microcontroller GmbH                *
*                                                                    *
*        Internet: www.segger.com    Support:  support@segger.com    *
*                                                                    *
**********************************************************************
----------------------------------------------------------------------
File        : ID_SCREEN.h
Purpose     : Generated file do NOT edit!
---------------------------END-OF-HEADER------------------------------
*/

#ifndef ID_SCREEN_H
#define ID_SCREEN_H

#include "AppWizard.h"

/*********************************************************************
*
*       Objects
*/
#define IMG_RENESAS_BG (GUI_ID_USER + 1)

/*********************************************************************
*
*       Slots
*/
void ID_SCREEN__APPW_NOTIFICATION_INITDIALOG(APPW_ACTION_ITEM * pAction, WM_HWIN hScreen, WM_MESSAGE * pMsg, int * pResult);

/*********************************************************************
*
*       Callback
*/
void cbID_SCREEN(WM_MESSAGE * pMsg);

#endif  // ID_SCREEN_H

/*************************** End of file ****************************/
