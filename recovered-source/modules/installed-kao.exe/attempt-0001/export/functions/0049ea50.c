/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049ea50 FUN_0049ea50
 * Signature and identifiers may be inferred. Body: 0049ea50-0049eab6
 * Decompiler message: 
 */

void FUN_0049ea50(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  
  if (param_5 != 0) {
    thunk_FUN_00438e60(param_1,param_2,param_3,param_4);
  }
  if (DAT_005e3564 == 0) {
    iVar1 = param_1 * 0x54;
    (&DAT_005e7d3c)[param_1 * 0x15] = *param_2;
    *(undefined4 *)(&DAT_005e7d40 + iVar1) = param_2[1];
    *(undefined4 *)(&DAT_005e7d44 + iVar1) = param_2[2];
    *(undefined4 *)(&DAT_005e7d60 + iVar1) = param_3;
    *(undefined4 *)(&DAT_005e7d64 + iVar1) = param_4;
  }
  return;
}

