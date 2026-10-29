/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007dbe FUN_10007dbe
 * Signature and identifiers may be inferred. Body: 10007dbe-10007ecd
 * Decompiler message: 
 */

undefined4 FUN_10007dbe(void)

{
  short sVar1;
  DWORD DVar2;
  DWORD DVar3;
  uint local_18;
  int local_8;
  
  FUN_10003483((uint *)s___ASStartBR__10016230);
  for (local_8 = 0; (&DAT_100157c8)[local_8] != 0; local_8 = local_8 + 1) {
  }
  FUN_10007cab(*(ushort *)(&DAT_100157c6 + local_8 * 2) + 2000);
  DAT_10017de4 = 0;
  local_18 = 0;
  do {
    if (5 < local_18) {
      DAT_10017de4 = DAT_10017de4 + 1;
      return 0;
    }
    DVar2 = GetTickCount();
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
      sVar1 = FUN_100073c2();
      if (sVar1 != 0) {
        FUN_10003483((uint *)s___ASRGSCase1__10016240);
        return 1;
      }
    }
    DVar3 = GetTickCount();
    if (DAT_10017de4 < DVar3 - DVar2) {
      DVar3 = GetTickCount();
      DAT_10017de4 = DVar3 - DVar2;
    }
    local_18 = local_18 + 1;
  } while( true );
}

