/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040147e thunk_FUN_004109f0
 * Signature and identifiers may be inferred. Body: 0040147e-00401482
 * Decompiler message: 
 */

void thunk_FUN_004109f0(float *param_1,int param_2,int param_3,float param_4)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  int iVar4;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [16];
  undefined1 auStack_10 [16];
  
  thunk_FUN_00410590(auStack_20,param_2);
  thunk_FUN_00410590(auStack_30,param_3);
  thunk_FUN_00498400(auStack_10,auStack_20,auStack_30,param_4);
  thunk_FUN_004980a0(param_1,auStack_10);
  if ((*(byte *)(param_2 + 1) & 0x80) != 0) {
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
  fStack_3c = (*(float *)(param_3 + 8) - *(float *)(param_2 + 8)) * param_4 +
              *(float *)(param_2 + 8);
  fStack_38 = (*(float *)(param_3 + 0xc) - *(float *)(param_2 + 0xc)) * param_4 +
              *(float *)(param_2 + 0xc);
  fStack_34 = (*(float *)(param_3 + 0x10) - *(float *)(param_2 + 0x10)) * param_4 +
              *(float *)(param_2 + 0x10);
  thunk_FUN_0042cef0(param_1,&fStack_3c);
  return;
}

