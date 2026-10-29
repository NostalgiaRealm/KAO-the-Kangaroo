/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041dad8 FUN_0041dad8
 * Signature and identifiers may be inferred. Body: 0041dad8-0041db4d
 * Decompiler message: 
 */

void FUN_0041dad8(int param_1)

{
  int iVar1;
  undefined4 uStack_18;
  undefined1 auStack_14 [2];
  short local_12;
  ushort local_10;
  undefined1 local_c [4];
  
  iVar1 = *(int *)(param_1 + 0x20);
  if ((*(int *)(iVar1 + 8) == 0) && (*(int **)(iVar1 + 0xc) != (int *)0x0)) {
    FUN_00411390(*(int **)(iVar1 + 0xc),0);
    uStack_18 = 0x41db05;
    FUN_004113d4(*(int **)(iVar1 + 0xc),auStack_14,6);
    if (local_12 != 0) {
      if (local_12 == 1) {
        uStack_18 = 6;
        FUN_00418d5c(*(int **)(iVar1 + 0xc),local_c,(uint)local_10,(int *)(iVar1 + 0x10),
                     (int *)(param_1 + 0x24));
      }
      else {
        uStack_18 = 0x41db41;
        FUN_00418208();
      }
    }
    *(undefined4 *)(iVar1 + 8) = uStack_18;
  }
  return;
}

