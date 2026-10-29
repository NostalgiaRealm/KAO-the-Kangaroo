/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007ece FUN_10007ece
 * Signature and identifiers may be inferred. Body: 10007ece-10007fdd
 * Decompiler message: 
 */

undefined4 FUN_10007ece(void)

{
  short sVar1;
  DWORD DVar2;
  DWORD DVar3;
  uint local_18;
  int local_8;
  
  FUN_10003483((uint *)s___ASStartBS__10016250);
  for (local_8 = 0; (&DAT_100157c8)[local_8] != 0; local_8 = local_8 + 1) {
  }
  FUN_10007cab(*(ushort *)(&DAT_100157c6 + local_8 * 2) + 2000);
  DAT_100183e0 = 0;
  local_18 = 0;
  do {
    if (5 < local_18) {
      DAT_100183e0 = DAT_100183e0 + 1;
      return 0;
    }
    DVar2 = GetTickCount();
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
      sVar1 = FUN_100072e5();
      if (sVar1 != 0) {
        FUN_10003483((uint *)s___ASSGSCase1__10016260);
        return 1;
      }
    }
    DVar3 = GetTickCount();
    if (DAT_100183e0 < DVar3 - DVar2) {
      DVar3 = GetTickCount();
      DAT_100183e0 = DVar3 - DVar2;
    }
    local_18 = local_18 + 1;
  } while( true );
}

