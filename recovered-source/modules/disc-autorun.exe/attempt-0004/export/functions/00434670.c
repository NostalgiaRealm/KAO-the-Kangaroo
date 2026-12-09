/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00434670 reviewed_launcher_00434670
 * Signature and identifiers may be inferred. Body: 00434670-0043467f
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00434670(int param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = FUN_00434d24(param_1,param_2,param_3);
  if (iVar1 != 0) {
    return *(undefined4 *)(iVar1 + 4);
  }
  return 0;
}

