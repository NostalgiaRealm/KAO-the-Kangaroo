/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455dac reviewed_launcher_00455dac
 * Signature and identifiers may be inferred. Body: 00455dac-00455ddb
 * Decompiler message: 
 */

void reviewed_launcher_00455dac(int *param_1)

{
  if ((param_1[0x93] != 0) && ((*(byte *)(param_1 + 8) & 8) == 0)) {
    FUN_004560d0(param_1,'\x01');
    FUN_00402e44((int *)param_1[0x93]);
    param_1[0x93] = 0;
  }
  return;
}

