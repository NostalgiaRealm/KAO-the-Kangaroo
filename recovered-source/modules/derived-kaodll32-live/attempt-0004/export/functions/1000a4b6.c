/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000a4b6 FUN_1000a4b6
 * Signature and identifiers may be inferred. Body: 1000a4b6-1000a53f
 * Decompiler message: 
 */

short __cdecl FUN_1000a4b6(int param_1,short param_2)

{
  short sVar1;
  short sVar2;
  
  if (*(short *)(&DAT_1001658d + param_1 * 0x24) == param_2) {
    sVar2 = FUN_1000a37a(param_1);
  }
  else {
    sVar1 = *(short *)(&DAT_1001658d + param_1 * 0x24);
    FUN_1000a641(param_1,param_2);
    sVar2 = FUN_1000a37a(param_1);
    FUN_1000a641(param_1,sVar1);
  }
  return sVar2;
}

