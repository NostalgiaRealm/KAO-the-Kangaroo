/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044f834 FUN_0044f834
 * Signature and identifiers may be inferred. Body: 0044f834-0044f8a9
 * Decompiler message: 
 */

void FUN_0044f834(int param_1,undefined *param_2,int *param_3)

{
  uint uVar1;
  LPBYTE pBVar2;
  char *pcVar3;
  int **ppiVar4;
  int *local_14;
  
  ppiVar4 = &local_14;
  local_14 = param_3;
  uVar1 = FUN_0044f80c(param_1,param_2);
  if ((int)uVar1 < 1) {
    FUN_00403ae8(param_3);
  }
  else {
    FUN_00403bd0(param_3,(undefined4 *)0x0,uVar1);
    pBVar2 = FUN_00403f2c((undefined *)*param_3);
    FUN_0044f8ac(param_1,param_2,pBVar2,(undefined1 *)ppiVar4,uVar1);
    if (((char)local_14 == '\x01') || ((char)local_14 == '\x02')) {
      pcVar3 = FUN_00403f2c((undefined *)*param_3);
      uVar1 = FUN_004086c4(pcVar3);
      FUN_0040409c(param_3,uVar1);
    }
    else {
      FUN_0044f52c(param_2);
    }
  }
  return;
}

