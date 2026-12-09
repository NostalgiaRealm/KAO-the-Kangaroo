/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a1d0 FUN_0042a1d0
 * Signature and identifiers may be inferred. Body: 0042a1d0-0042a22c
 * Decompiler message: 
 */

void FUN_0042a1d0(int param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  
  if (param_1 != 0) {
    if (DAT_0047d780 == (int *)0x0) {
      DAT_0047d780 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',
                                         param_3);
    }
    iVar1 = FUN_0040f8bc((int)DAT_0047d780,param_1);
    if (param_2 == '\0') {
      if (iVar1 != -1) {
        FUN_0040f750(DAT_0047d780,iVar1);
      }
    }
    else if (iVar1 == -1) {
      FUN_0040f704(DAT_0047d780,param_1);
    }
  }
  return;
}

