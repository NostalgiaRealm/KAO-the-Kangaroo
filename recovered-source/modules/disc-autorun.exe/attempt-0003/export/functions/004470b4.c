/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004470b4 reviewed_launcher_004470b4
 * Signature and identifiers may be inferred. Body: 004470b4-00447111;00447119-0044711c
 * Decompiler message: 
 */

void reviewed_launcher_004470b4(int param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined1 *puStack_10;
  
  if (*(char *)(param_1 + 0x49) != '\0') {
    if (*(int *)(param_2 + 4) == 0) {
      puStack_10 = (undefined1 *)0x4470e0;
      piVar1 = FUN_00416cd4((int *)&PTR_FUN_004157e8,'\x01',param_3);
      puStack_14 = &UNK_00447112;
      uStack_18 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_18;
      puStack_10 = &stack0xfffffffc;
      (**(code **)(**(int **)(param_1 + 0x58) + 8))(*(int **)(param_1 + 0x58),piVar1);
      *in_FS_OFFSET = uStack_18;
      puStack_10 = (undefined1 *)0x447119;
      puStack_14 = (undefined *)0x447111;
      FUN_00402e44(piVar1);
      return;
    }
    puStack_10 = (undefined1 *)0x4470d2;
    (**(code **)(**(int **)(param_1 + 0x58) + 8))
              (*(int **)(param_1 + 0x58),*(undefined4 *)(param_2 + 8));
  }
  return;
}

