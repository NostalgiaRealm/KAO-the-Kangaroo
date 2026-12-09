/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478988 reviewed_launcher_00478988
 * Signature and identifiers may be inferred. Body: 00478988-00478ac9
 * Decompiler message: 
 */

void reviewed_launcher_00478988(int param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_2c;
  undefined *puStack_28;
  undefined1 *puStack_24;
  uint *puStack_14;
  int iStack_10;
  int iStack_c;
  undefined4 uStack_8;
  
  puStack_24 = &stack0xfffffffc;
  puStack_14 = (uint *)0x0;
  puStack_28 = &UNK_00478aca;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_8 = param_2;
  if (-1 < DAT_0048e624) {
    iVar2 = DAT_0048e624 + 1;
    uVar3 = iVar2 == 0;
    iStack_c = 0;
    puVar1 = &DAT_0047d930;
    puStack_24 = &stack0xfffffffc;
    do {
      FUN_0042c2bc(*(int *)(param_1 + 0x2e4),(int *)&puStack_14);
      FUN_00403e78(puStack_14,(uint *)*puVar1);
      if ((bool)uVar3) break;
      iStack_c = iStack_c + 1;
      puVar1 = (undefined4 *)((int)puVar1 + 0xfc6);
      iVar2 = iVar2 + -1;
      uVar3 = iVar2 == 0;
    } while (!(bool)uVar3);
  }
  iStack_10 = iStack_c;
  (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb8))(*(int **)(param_1 + 0x2fc),0);
  (**(code **)(**(int **)(param_1 + 0x2fc) + 0x5c))(*(int **)(param_1 + 0x2fc),0);
  (**(code **)(**(int **)(param_1 + 0x3b4) + 0xb8))(*(int **)(param_1 + 0x3b4),0);
  (**(code **)(**(int **)(param_1 + 0x3b4) + 0x5c))(*(int **)(param_1 + 0x3b4),0);
  if (*(char *)(iStack_10 * 0xfc6 + 0x47d940) == '\0') {
    (**(code **)(**(int **)(param_1 + 0x2f4) + 0x5c))(*(int **)(param_1 + 0x2f4),0);
  }
  else {
    (**(code **)(**(int **)(param_1 + 0x2f4) + 0x5c))(*(int **)(param_1 + 0x2f4),1);
  }
  iVar2 = (**(code **)(*(int *)(param_1 + 0x408) + 0x48))();
  if (-1 < iVar2 + -1) {
    puVar1 = &DAT_0047d930;
    do {
      if (*(int *)((int)puVar1 + iStack_10 * 0xfc6 + 0x1e) != 0) {
        (**(code **)(**(int **)(param_1 + 0x2fc) + 0x5c))(*(int **)(param_1 + 0x2fc),1);
      }
      if (*(int *)((int)puVar1 + iStack_10 * 0xfc6 + 0x22) != 0) {
        (**(code **)(**(int **)(param_1 + 0x3b4) + 0x5c))(*(int **)(param_1 + 0x3b4),1);
      }
      puVar1 = puVar1 + 5;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_004783a0(param_1);
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &UNK_00478ad1;
  puStack_28 = (undefined *)0x478ac9;
  FUN_00403ae8((int *)&puStack_14);
  return;
}

