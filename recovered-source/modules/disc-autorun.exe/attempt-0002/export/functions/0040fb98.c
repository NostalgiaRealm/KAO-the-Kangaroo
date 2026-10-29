/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fb98 FUN_0040fb98
 * Signature and identifiers may be inferred. Body: 0040fb98-0040fc13
 * Decompiler message: 
 */

void FUN_0040fb98(int param_1,int param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x40fbaa;
  FUN_0040fc20(param_1);
  puStack_14 = &LAB_0040fc14;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  if (*(char *)(param_1 + 0x20) != '\x01') {
    puStack_10 = &stack0xfffffffc;
    iVar1 = FUN_0040f8bc(*(int *)(param_1 + 4),param_2);
    if (iVar1 != -1) {
      if (*(char *)(param_1 + 0x20) == '\x02') {
        FUN_0040f7ec(**(undefined4 **)(param_1 + 4),(undefined4 *)PTR_LAB_0047cb94,param_2);
      }
      goto LAB_0040fbfe;
    }
  }
  FUN_0040f704(*(int **)(param_1 + 4),param_2);
LAB_0040fbfe:
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0040fc1b;
  puStack_14 = (undefined1 *)0x40fc13;
  FUN_0040fc84(param_1);
  return;
}

