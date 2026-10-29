/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00429bac FUN_00429bac
 * Signature and identifiers may be inferred. Body: 00429bac-00429bdd
 * Decompiler message: 
 */

void FUN_00429bac(int *param_1,undefined4 param_2,undefined4 param_3,char param_4,undefined4 param_5
                 )

{
  if (param_4 == '\0') {
    FUN_00403020((int *)param_1[0xe],param_2,param_3);
    param_2 = 0;
  }
  (**(code **)(*param_1 + 0x20))(param_1,param_2,param_3,param_5);
  return;
}

