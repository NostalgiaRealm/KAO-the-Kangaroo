/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001163 thunk_FUN_10003320
 * Signature and identifiers may be inferred. Body: 10001163-10001167
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10003320(uint param_1,int *param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if (param_1 == 0) {
    *param_2 = 0;
    *param_3 = 0;
    return;
  }
  uVar2 = 1;
  iVar3 = 0;
  iVar4 = 0;
  uVar1 = param_1 & 1;
  while (uVar1 == 0) {
    uVar2 = uVar2 << 1;
    iVar4 = iVar4 + 1;
    uVar1 = param_1 & uVar2;
  }
  for (; (param_1 & uVar2) != 0; uVar2 = uVar2 << 1) {
    iVar3 = iVar3 + 1;
  }
  *param_2 = iVar4;
  *param_3 = iVar3;
  return;
}

