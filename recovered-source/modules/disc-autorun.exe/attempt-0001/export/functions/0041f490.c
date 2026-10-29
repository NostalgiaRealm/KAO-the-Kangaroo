/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f490 FUN_0041f490
 * Signature and identifiers may be inferred. Body: 0041f490-0041f5ad
 * Decompiler message: 
 */

void FUN_0041f490(int param_1,char param_2)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  code *pcVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_c;
  int local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_c = (undefined4 *)0x0;
  puStack_20 = &LAB_0041f5ae;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (param_2 != *(char *)(param_1 + 0x1f)) {
    pcVar3 = (code *)0x0;
    if (param_2 == '\0') {
      FUN_0041f5bc(param_1,'\0');
      if (*(int **)(param_1 + 4) != (int *)0x0) {
        FUN_00417fa4(*(int **)(param_1 + 4),0);
      }
      DeleteDC(*(HDC *)(param_1 + 0x20));
      *(undefined4 *)(param_1 + 0x20) = 0;
    }
    else if (param_2 == '\x01') {
      if (*(char *)(param_1 + 0x1f) == '\x02') goto LAB_0041f598;
      pcVar3 = (code *)&DAT_00406664;
      puStack_1c = &stack0xfffffffc;
    }
    else {
      puStack_1c = &stack0xfffffffc;
      if (param_2 == '\x02') {
        puStack_1c = &stack0xfffffffc;
        if (*(int **)(param_1 + 4) != (int *)0x0) {
          puStack_1c = &stack0xfffffffc;
          FUN_00417fa4(*(int **)(param_1 + 4),0);
        }
        if (*(HDC *)(param_1 + 0x20) != (HDC)0x0) {
          DeleteDC(*(HDC *)(param_1 + 0x20));
        }
        pcVar3 = (code *)&DAT_0040663c;
      }
    }
    if (pcVar3 != (code *)0x0) {
      uVar1 = FUN_0041fa08(param_1);
      piVar2 = (int *)FUN_0041fa20(param_1,extraout_EDX,extraout_ECX);
      local_8 = (**(code **)(*piVar2 + 0x18))(piVar2,uVar1);
      FUN_00403f2c(*(undefined **)(local_8 + 0xc));
      FUN_00403f2c(*(undefined **)(local_8 + 8));
      FUN_00403f2c(*(undefined **)(local_8 + 4));
      uVar1 = (*pcVar3)();
      *(undefined4 *)(param_1 + 0x20) = uVar1;
      if (*(int *)(param_1 + 0x20) == 0) {
        FUN_0040545c((undefined4 *)PTR_PTR_0047cd00,(int *)&local_c);
        FUN_0041f080(local_c);
      }
      if (*(int **)(param_1 + 4) != (int *)0x0) {
        FUN_00417fa4(*(int **)(param_1 + 4),*(int *)(param_1 + 0x20));
      }
    }
    *(char *)(param_1 + 0x1f) = param_2;
  }
LAB_0041f598:
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0041f5b5;
  puStack_20 = (undefined1 *)0x41f5ad;
  FUN_00403ae8((int *)&local_c);
  return;
}

