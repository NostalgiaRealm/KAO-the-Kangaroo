/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004113d4 FUN_004113d4
 * Signature and identifiers may be inferred. Body: 004113d4-0041140a
 * Decompiler message: 
 */

void FUN_004113d4(int *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  
  if (param_3 != 0) {
    iVar1 = (**(code **)(*param_1 + 4))(param_1,param_2,param_3);
    if (param_3 != iVar1) {
      piVar2 = FUN_0040b130((int *)&DAT_0040de58,'\x01',(undefined4 *)PTR_PTR_0047cd60);
      FUN_0040359c(piVar2);
    }
  }
  return;
}

