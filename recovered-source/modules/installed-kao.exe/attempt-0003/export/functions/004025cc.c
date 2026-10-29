/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004025cc thunk_FUN_00410ae0
 * Signature and identifiers may be inferred. Body: 004025cc-004025d0
 * Decompiler message: 
 */

void thunk_FUN_00410ae0(float *param_1,int param_2)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  int iVar4;
  undefined1 auStack_10 [16];
  
  thunk_FUN_00410820(auStack_10,param_2);
  thunk_FUN_004980a0(param_1,auStack_10);
  if ((*(uint *)(param_2 + 4) & 0x2000) != 0) {
    iVar4 = 3;
    pfVar3 = param_1;
    do {
      iVar2 = 3;
      pfVar1 = pfVar3;
      do {
        *pfVar1 = -*pfVar1;
        pfVar1 = pfVar1 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      pfVar3 = pfVar3 + 4;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  thunk_FUN_0042cef0(param_1,param_2);
  return;
}

