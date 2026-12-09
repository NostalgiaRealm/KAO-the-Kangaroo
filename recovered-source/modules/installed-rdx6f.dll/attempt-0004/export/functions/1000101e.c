/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000101e thunk_FUN_100033e0
 * Signature and identifiers may be inferred. Body: 1000101e-10001022
 * Decompiler message: 
 */

undefined4 thunk_FUN_100033e0(undefined4 *param_1,undefined4 *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = param_1[4];
  if (((uVar1 == 0) || (param_1[1] != 0x4400)) && (param_1[1] != 0x400)) {
    return 1;
  }
  uVar2 = param_2[4];
  if ((param_2[3] == uVar2) ||
     ((((0xe < param_1[3] - uVar1 && (param_1[3] - uVar1 < param_2[3] - uVar2)) &&
       ((uVar1 != 0 && (uVar1 <= uVar2)))) || ((uVar2 == 0 && (uVar1 != 0)))))) {
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
  }
  return 1;
}

