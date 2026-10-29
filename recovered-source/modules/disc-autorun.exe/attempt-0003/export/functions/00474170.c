/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00474170 reviewed_launcher_00474170
 * Signature and identifiers may be inferred. Body: 00474170-00474297
 * Decompiler message: 
 */

void reviewed_launcher_00474170(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 uVar4;
  
  uVar2 = FUN_004084b4("data\\kao.dat");
  if ((char)uVar2 == '\0') {
    uVar4 = 1;
    func_0x0044d36c(*(undefined4 *)(param_1 + 0x2e0));
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_004742b8);
    iVar3 = 3;
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_004742c4);
    if ((bool)uVar4) {
      iVar3 = 2;
    }
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_004742d0);
    if ((bool)uVar4) {
      iVar3 = 5;
    }
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_004742dc);
    if ((bool)uVar4) {
      iVar3 = 4;
    }
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_004742e8);
    if ((bool)uVar4) {
      iVar3 = 7;
    }
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_004742f4);
    if ((bool)uVar4) {
      iVar3 = 6;
    }
    FUN_00403e78(*(uint **)PTR_DAT_0047caa8,(uint *)&UNK_00474300);
    if ((bool)uVar4) {
      iVar3 = 8;
    }
    sVar1 = func_0x0044e50c(*(undefined4 *)(iVar3 * 4 + 0x47c550),1,0x14,0);
    if (sVar1 == 3) {
      FUN_0042c2ec(*(int *)(*(int *)PTR_DAT_0047cb9c + 0x2d0),(uint *)"WAIT...");
      FUN_0044a460();
    }
    if (sVar1 == 1) {
      func_0x0044d36c(*(undefined4 *)(param_1 + 0x2e0),1);
    }
  }
  return;
}

