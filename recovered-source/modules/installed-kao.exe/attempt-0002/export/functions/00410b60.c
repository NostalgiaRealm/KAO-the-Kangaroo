/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00410b60 FUN_00410b60
 * Signature and identifiers may be inferred. Body: 00410b60-00410c1d
 * Decompiler message: 
 */

void FUN_00410b60(float *param_1,float *param_2,float *param_3,float param_4)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  int iVar4;
  float local_3c;
  float local_38;
  float local_34;
  undefined1 local_30 [16];
  undefined1 local_20 [16];
  undefined1 local_10 [16];
  
  thunk_FUN_00410820(local_20,param_2);
  thunk_FUN_00410820(local_30,param_3);
  thunk_FUN_00498400(local_10,local_20,local_30,param_4);
  thunk_FUN_004980a0(param_1,local_10);
  if (((uint)param_2[1] & 0x2000) != 0) {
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
  local_3c = (*param_3 - *param_2) * param_4 + *param_2;
  local_38 = (param_3[1] - param_2[1]) * param_4 + param_2[1];
  local_34 = (param_3[2] - param_2[2]) * param_4 + param_2[2];
  thunk_FUN_0042cef0(param_1,&local_3c);
  return;
}

