/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10002c70 FUN_10002c70
 * Signature and identifiers may be inferred. Body: 10002c70-10002dba
 * Decompiler message: 
 */

undefined4
FUN_10002c70(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
            int param_6)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  uint local_18 [6];
  
  uVar3 = 0;
  bVar4 = *(int *)(param_4 + 8) != 0;
  local_18[3] = 0x10;
  local_18[4] = 0x18;
  local_18[5] = 0x20;
  local_18[0] = 1;
  local_18[1] = 2;
  local_18[2] = 4;
  if (bVar4 == (*(int *)(param_6 + 0x2fac) != 0)) {
    return 1;
  }
  if (!bVar4) {
    param_4 = param_5;
  }
  if ((*(byte *)(param_4 + 0x80) & 8) == 0) {
    return 1;
  }
  *(undefined4 *)(param_6 + 0xa8) = 0;
  *(undefined4 *)(param_6 + 0xa4) = 0;
  do {
    uVar1 = *(undefined4 *)((int)local_18 + uVar3 + 0xc);
    uVar2 = thunk_FUN_10003260(uVar1);
    if ((*(uint *)(param_4 + 0x9c) & uVar2) != 0) {
      *(uint *)(param_6 + 0xa4) = *(uint *)(param_6 + 0xa4) | *(uint *)((int)local_18 + uVar3);
    }
    uVar2 = thunk_FUN_10003260(uVar1);
    if ((*(uint *)(param_4 + 0xa0) & uVar2) != 0) {
      *(uint *)(param_6 + 0xa8) = *(uint *)(param_6 + 0xa8) | *(uint *)((int)local_18 + uVar3);
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0xc);
  if (bVar4) {
    *(undefined4 *)(param_6 + 0x2fa8) = 0x4000;
  }
  else {
    *(undefined4 *)(param_6 + 0x2fa8) = 0x800;
  }
  *(undefined4 *)(param_6 + 0x10) = *param_1;
  *(undefined4 *)(param_6 + 0x14) = param_1[1];
  *(undefined4 *)(param_6 + 0x18) = param_1[2];
  uVar1 = param_1[3];
  *(undefined4 *)(param_6 + 0x2fa4) = 1;
  *(undefined4 *)(param_6 + 0x1c) = uVar1;
  return 0;
}

