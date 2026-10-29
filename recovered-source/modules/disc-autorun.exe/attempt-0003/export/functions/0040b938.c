/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040b938 FUN_0040b938
 * Signature and identifiers may be inferred. Body: 0040b938-0040b95a
 * Decompiler message: 
 */

undefined4 FUN_0040b938(undefined *param_1,int param_2)

{
  undefined4 uVar1;
  byte *pbVar2;
  
  uVar1 = 0;
  if (DAT_0047d5b8 != '\0') {
    pbVar2 = FUN_00403f2c(param_1);
    uVar1 = FUN_0040b8c0(pbVar2,param_2 + -1);
  }
  return uVar1;
}

