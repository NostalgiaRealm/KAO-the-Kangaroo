/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403102 thunk_FUN_0043edb0
 * Signature and identifiers may be inferred. Body: 00403102-00403106
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043edb0(undefined4 param_1,int param_2)

{
  int iVar1;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar1 = DAT_0063575c + param_2 * 0x4c;
  thunk_FUN_00426e90(s_vCameraOriginPos_____i_004d1e04,iVar1);
  fStack_c = (*(float *)(iVar1 + 0x20) + *(float *)(iVar1 + 0x2c)) * 0.5;
  fStack_8 = (*(float *)(iVar1 + 0x24) + *(float *)(iVar1 + 0x30)) * 0.5;
  fStack_4 = (*(float *)(iVar1 + 0x28) + *(float *)(iVar1 + 0x34)) * 0.5;
  thunk_FUN_00429f50(&fStack_c);
  return 1;
}

