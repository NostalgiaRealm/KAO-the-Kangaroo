/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10005ee0 explicit_callback_body_10005ee0
 * Signature and identifiers may be inferred. Body: 10005ee0-10005fe7
 * Decompiler message: 
 */

undefined4 explicit_callback_body_10005ee0(int *param_1,int *param_2)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  piVar2 = param_2;
  piVar4 = param_1;
  uVar1 = param_1[1];
  if ((uVar1 & 0xe7e9c) != 0) {
    return 1;
  }
  if (param_2[1] != param_1[3]) {
    return 1;
  }
  if ((param_2[1] == 8) && ((uVar1 & 0x20) == 0)) {
    return 1;
  }
  if (*param_2 == 0) {
    if ((uVar1 & 3) == 0) {
      param_2[10] = 1;
      piVar4 = param_2 + 2;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *piVar4 = *param_1;
        param_1 = param_1 + 1;
        piVar4 = piVar4 + 1;
      }
      return 1;
    }
    return 1;
  }
  if ((uVar1 & 2) == 0) {
    if ((uVar1 & 1) == 0) {
      return 1;
    }
    thunk_FUN_10003320(param_1[4],(int *)&param_2,(int *)&param_1);
    if (piVar4[3] == 0x10) {
      if ((*piVar2 == 1) && (param_1 == (int *)0x4)) {
        return 1;
      }
      if ((*piVar2 == 2) && (param_1 != (int *)0x4)) {
        return 1;
      }
    }
    piVar5 = piVar2 + 2;
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar5 = *piVar4;
      piVar4 = piVar4 + 1;
      piVar5 = piVar5 + 1;
    }
    piVar2[10] = 1;
    return 0;
  }
  return 1;
}

