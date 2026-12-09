/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447d64 reviewed_launcher_00447d64
 * Signature and identifiers may be inferred. Body: 00447d64-00447db9
 * Decompiler message: 
 */

void reviewed_launcher_00447d64(int param_1,int param_2)

{
  int *piVar1;
  undefined4 auStack_1c [4];
  
  FUN_00431b3c(param_1);
  if (*(int *)(param_2 + 8) == 0) {
    FUN_0042d260(param_1,0xb039,0,*(undefined4 *)(param_2 + 4));
    piVar1 = *(int **)(param_2 + 4);
    if (param_1 == piVar1[0x24]) {
      FUN_0042bcc4((int)piVar1,auStack_1c);
      FUN_00403020(piVar1,0xffffffff,auStack_1c);
    }
  }
  return;
}

