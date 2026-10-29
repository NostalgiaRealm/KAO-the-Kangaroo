/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411070 reviewed_launcher_00411070
 * Signature and identifiers may be inferred. Body: 00411070-00411097
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00411070(int param_1,int param_2)

{
  if ((param_2 < 0) || (*(int *)(param_1 + 0x10) <= param_2)) {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047ccf8,param_2);
  }
  return *(undefined4 *)(*(int *)(param_1 + 0xc) + 4 + param_2 * 8);
}

