/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100058d9 FUN_100058d9
 * Signature and identifiers may be inferred. Body: 100058d9-10005970
 * Decompiler message: 
 */

uint FUN_100058d9(HFILE param_1,LPVOID param_2,uint param_3)

{
  UINT UVar1;
  uint uVar2;
  LPVOID local_8;
  
  uVar2 = param_3;
  local_8 = param_2;
  while( true ) {
    if (param_3 < 0x7801) {
      UVar1 = _lread(param_1,local_8,param_3 & 0xffff);
      if (UVar1 != (param_3 & 0xffff)) {
        uVar2 = 0;
      }
      return uVar2;
    }
    UVar1 = _lread(param_1,local_8,0x7800);
    if (UVar1 != 0x7800) break;
    param_3 = param_3 - 0x7800;
    local_8 = (LPVOID)((int)local_8 + 0x7800);
  }
  return 0;
}

