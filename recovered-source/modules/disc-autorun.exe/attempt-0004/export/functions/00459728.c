/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00459728 FUN_00459728
 * Signature and identifiers may be inferred. Body: 00459728-00459912;0045992a-0045992f
 * Decompiler message: 
 */

void FUN_00459728(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  byte bVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  bVar4 = 0;
  puStack_18 = (undefined1 *)0x459743;
  FUN_00402abc(param_2,0x26c,0);
  ppuVar2 = &PTR_FUN_0047bc48;
  puVar3 = param_2;
  for (iVar1 = 0x1d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *ppuVar2;
    ppuVar2 = ppuVar2 + (uint)bVar4 * -2 + 1;
    puVar3 = puVar3 + (uint)bVar4 * -2 + 1;
  }
  param_2[0x2a] = param_2;
  puStack_18 = (undefined1 *)0x459777;
  FUN_0045a7b0(param_2 + 0x2a,0x3d,0x1c2);
  puStack_1c = &LAB_00459913;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  param_2[0x1d] = &LAB_00459610;
  param_2[0x22] = param_1;
  param_2[0x2c] = param_2 + 0x1d;
  puStack_18 = &stack0xfffffffc;
  FUN_00411390(*(int **)(*(int *)(param_1 + 0x20) + 8),0);
  FUN_0045bf58((int)(param_2 + 0x2a),*(undefined4 *)(*(int *)(param_1 + 0x20) + 8));
  FUN_0045aab4(param_2 + 0x2a,-1);
  param_2[0x35] = 1;
  param_2[0x36] = 1 << (*(byte *)(param_1 + 0x3b) & 0x1f);
  param_2[0x3d] = -(uint)(*(char *)(param_1 + 0x34) != '\0');
  if (*(char *)(param_1 + 0x35) != '\0') {
    param_2[0x34] = 1;
  }
  if ((*(char *)(param_1 + 0x36) == '\x01') || (param_2[0x34] == 1)) {
    param_2[0x3e] = 0xffffffff;
    param_2[0x41] = 0xec;
  }
  if (*(char *)(param_1 + 0x3a) == '\x01') {
    param_2[0x3b] = 1;
    param_2[0x40] = 0;
    param_2[0x3f] = 1;
  }
  param_2[0x27] = param_2[0x3b];
  *(bool *)(param_2 + 0x28) = param_2[0x40] != 0;
  param_2[0x29] = param_2[0x3f];
  if (*(char *)(param_1 + 0x38) != '\0') {
    iVar1 = FUN_0045ac00(param_2 + 0x2a);
    if (iVar1 != 0) {
      param_2[0x44] = param_2[0x40];
      param_2[0x3b] = 1;
      param_2[0x40] = 0;
      param_2[0x3f] = 1;
      param_2[0x39] = 0xffffffff;
    }
  }
  *in_FS_OFFSET = uStack_20;
  return;
}

