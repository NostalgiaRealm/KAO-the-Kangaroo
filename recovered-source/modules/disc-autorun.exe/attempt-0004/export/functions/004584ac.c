/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004584ac reviewed_launcher_004584ac
 * Signature and identifiers may be inferred. Body: 004584ac-0045851b
 * Decompiler message: 
 */

void reviewed_launcher_004584ac(int *param_1,int *param_2)

{
  if (DAT_0047d898 == (HMODULE)0x0) {
    DAT_0047d898 = LoadLibraryA("RICHED32.DLL");
    if (DAT_0047d898 < (HMODULE)0x21) {
      DAT_0047d898 = (HMODULE)0x0;
    }
  }
  FUN_004253c0(param_1,param_2);
  FUN_0042f384(param_1,(int)param_2,"RICHEDIT");
  param_2[1] = param_2[1] | *(uint *)(&DAT_0047bc2c + (uint)*(byte *)(param_1 + 0x86) * 4) |
               *(uint *)(&DAT_0047bc34 + (uint)*(byte *)(param_1 + 0x90) * 4);
  param_2[9] = param_2[9] & 0xfffffffc;
  return;
}

