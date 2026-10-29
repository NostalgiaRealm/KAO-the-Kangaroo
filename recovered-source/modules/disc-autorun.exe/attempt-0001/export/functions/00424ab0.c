/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424ab0 FUN_00424ab0
 * Signature and identifiers may be inferred. Body: 00424ab0-00424b63
 * Decompiler message: 
 */

void FUN_00424ab0(int *param_1,int *param_2)

{
  FUN_0042f458(param_1,param_2);
  FUN_0042f384(param_1,(int)param_2,"EDIT");
  param_2[1] = param_2[1] | 0xc0U | *(uint *)(&DAT_0047b61c + (uint)*(byte *)(param_1 + 0x7d) * 4) |
               *(uint *)(&DAT_0047b634 + (uint)(*(char *)((int)param_1 + 0x1f5) != '\0') * 4) |
               *(uint *)(&DAT_0047b63c + (uint)*(byte *)((int)param_1 + 0x1f6) * 4) |
               *(uint *)(&DAT_0047b644 + (uint)*(byte *)((int)param_1 + 0x1fb) * 4) |
               *(uint *)(&DAT_0047b650 + (uint)*(byte *)((int)param_1 + 0x1f9) * 4) |
               *(uint *)(&DAT_0047b658 + (uint)*(byte *)((int)param_1 + 0x1fa) * 4);
  if (((*PTR_DAT_0047cbc0 != '\0') && ((char)param_1[0x4e] != '\0')) &&
     ((char)param_1[0x7d] == '\x01')) {
    param_2[1] = param_2[1] & 0xff7fffff;
    param_2[2] = param_2[2] | 0x200;
  }
  return;
}

