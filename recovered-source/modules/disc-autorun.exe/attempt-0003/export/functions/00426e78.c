/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426e78 reviewed_launcher_00426e78
 * Signature and identifiers may be inferred. Body: 00426e78-00426ea1
 * Decompiler message: 
 */

bool reviewed_launcher_00426e78(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = FUN_00403020(param_1,param_2,param_3);
  if (cVar1 == '\0') {
    return true;
  }
  return (char)param_1[0x7e] != '\x01';
}

