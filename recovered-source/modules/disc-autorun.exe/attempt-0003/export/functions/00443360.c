/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00443360 reviewed_launcher_00443360
 * Signature and identifiers may be inferred. Body: 00443360-004433ad
 * Decompiler message: 
 */

void reviewed_launcher_00443360(int *param_1,int *param_2)

{
  FUN_00442b94(param_1,param_2);
  param_2[1] = param_2[1] | *(uint *)(&DAT_0047b9a8 + (uint)*(byte *)(param_1 + 0x82) * 4);
  if (((*PTR_DAT_0047cbc0 != '\0') && ((char)param_1[0x4e] != '\0')) &&
     ((char)param_1[0x82] == '\x01')) {
    param_2[1] = param_2[1] & 0xff7fffff;
    param_2[2] = param_2[2] | 0x200;
  }
  return;
}

