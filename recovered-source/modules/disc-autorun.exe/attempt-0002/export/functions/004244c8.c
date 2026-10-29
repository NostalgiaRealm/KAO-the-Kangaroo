/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004244c8 FUN_004244c8
 * Signature and identifiers may be inferred. Body: 004244c8-004244f4
 * Decompiler message: 
 */

void FUN_004244c8(int *param_1,int param_2,char param_3)

{
  FUN_0042b890(param_1,param_2,param_3);
  if ((param_3 == '\x01') && (param_2 == param_1[0x4a])) {
    param_1[0x4a] = 0;
  }
  return;
}

