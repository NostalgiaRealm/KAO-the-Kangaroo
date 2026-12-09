/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00450444 reviewed_launcher_00450444
 * Signature and identifiers may be inferred. Body: 00450444-0045049f
 * Decompiler message: 
 */

void reviewed_launcher_00450444(int *param_1,char param_2)

{
  int *piVar1;
  undefined4 uVar2;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00402e44((int *)piVar1[1]);
  FUN_004504a0((int)piVar1);
  if (DAT_0047bb9c != (int *)0x0) {
    uVar2 = FUN_004503a4((int)DAT_0047bb9c);
    if ((char)uVar2 != '\0') {
      FUN_00402e44(DAT_0047bb9c);
      DAT_0047bb9c = (int *)0x0;
    }
  }
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

