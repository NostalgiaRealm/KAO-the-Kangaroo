/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00411020 reviewed_ilt_target_00411020
 * Signature and identifiers may be inferred. Body: 00411020-00411089
 * Decompiler message: 
 */

void reviewed_ilt_target_00411020(int param_1,undefined4 param_2)

{
  float *pfVar1;
  int iVar2;
  
  thunk_FUN_0042ebd0();
  thunk_FUN_0042ebd0(s_____s____004ce1bc,param_2);
  iVar2 = 4;
  pfVar1 = (float *)(param_1 + 4);
  do {
    thunk_FUN_0042ebd0(0x4ce1a4,(double)pfVar1[-1],(double)*pfVar1,(double)pfVar1[1]);
    pfVar1 = pfVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  thunk_FUN_0042ebd0();
  return;
}

