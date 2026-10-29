/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007fde FUN_10007fde
 * Signature and identifiers may be inferred. Body: 10007fde-100080c6
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10007fde(int param_1,int param_2)

{
  int iVar1;
  DWORD DVar2;
  uint local_74 [25];
  int local_10;
  undefined4 local_c;
  DWORD local_8;
  
  local_8 = GetTickCount();
  local_10 = 0;
  while( true ) {
    if (0xe < local_10) {
      return local_c;
    }
    iVar1 = FUN_10007950();
    if (iVar1 == 0) {
      FUN_10003483((uint *)s___ASRSQError__10016270);
      return 2;
    }
    _sprintf((char *)local_74,s___i__i_10016280,iVar1,param_1);
    FUN_10003483(local_74);
    iVar1 = FUN_1000ba90(iVar1 - param_1);
    if (iVar1 <= param_2) {
      return 0;
    }
    FUN_10003483((uint *)s___ASRSQFailed__10016288);
    local_c = 1;
    DVar2 = GetTickCount();
    if (5000 < DVar2 - local_8) break;
    local_10 = local_10 + 1;
  }
  FUN_10003483((uint *)s___ASRSQTmError__10016298);
  return 1;
}

