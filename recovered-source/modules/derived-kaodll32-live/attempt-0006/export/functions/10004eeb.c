/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004eeb FUN_10004eeb
 * Signature and identifiers may be inferred. Body: 10004eeb-10004f63;10004f69-10004f90
 * Decompiler message: 
 */

undefined2 __cdecl FUN_10004eeb(int *param_1)

{
  short sVar1;
  undefined2 uVar2;
  
  if (*param_1 == 0xc) {
    sVar1 = *(short *)((int)param_1 + 10);
  }
  else {
    if (param_1[8] != 0) {
      return (short)param_1[8];
    }
    sVar1 = *(short *)((int)param_1 + 0xe);
  }
  if (sVar1 == 1) {
    uVar2 = 2;
  }
  else if (sVar1 == 4) {
    uVar2 = 0x10;
  }
  else if (sVar1 == 8) {
    uVar2 = 0x100;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

