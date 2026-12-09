/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001005 thunk_FUN_10002e70
 * Signature and identifiers may be inferred. Body: 10001005-10001009
 * Decompiler message: 
 */

undefined4 thunk_FUN_10002e70(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  if (*(int *)(param_1 + 0x4c) == 0x40) {
    if (((*(int *)(param_1 + 0x54) == *(int *)(param_2 + 0x2f94)) &&
        (*(uint *)(param_2 + 0xa0) < 0x95)) &&
       (uVar2 = *(uint *)(param_1 + 0xc), uVar2 <= *(uint *)(param_2 + 0x2fb8))) {
      uVar3 = *(ushort *)(param_1 + 8) * uVar2 * *(int *)(param_1 + 0x54) >> 3;
      iVar4 = *(ushort *)(param_1 + 8) * uVar2 * 2;
      if (iVar4 + uVar3 * 2 < *(uint *)(param_2 + 0x2f98)) {
        iVar1 = *(uint *)(param_2 + 0xa0) * 0x50 + param_2;
        *(undefined4 *)(iVar1 + 0xf8) = 0;
        if (iVar4 + uVar3 * 3 < *(uint *)(param_2 + 0x2f98)) {
          *(undefined4 *)(iVar1 + 0xf8) = 1;
        }
        *(undefined4 *)(iVar1 + 0xf8) = 1;
        *(uint *)(iVar1 + 0xac) = (uint)*(ushort *)(param_1 + 0xc);
        *(uint *)(iVar1 + 0xb4) = (uint)*(ushort *)(param_1 + 8);
        *(uint *)(iVar1 + 0xb8) = (uint)*(byte *)(param_1 + 0x54);
        *(undefined4 *)(iVar1 + 0xb0) = *(undefined4 *)(param_1 + 0x10);
        puVar5 = (undefined4 *)(param_1 + 0x48);
        puVar6 = (undefined4 *)(iVar1 + 0xd4);
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        *(undefined4 *)(iVar1 + 0xf4) = 0;
        thunk_FUN_10003320(*(uint *)(param_1 + 0x58),(int *)(iVar1 + 0xbc),(int *)(iVar1 + 200));
        thunk_FUN_10003320(*(uint *)(param_1 + 0x5c),(int *)(iVar1 + 0xc0),(int *)(iVar1 + 0xcc));
        thunk_FUN_10003320(*(uint *)(param_1 + 0x60),(int *)(iVar1 + 0xc4),(int *)(iVar1 + 0xd0));
        *(int *)(param_2 + 0xa0) = *(int *)(param_2 + 0xa0) + 1;
      }
    }
  }
  return 1;
}

