/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00465610 reviewed_ilt_target_00465610
 * Signature and identifiers may be inferred. Body: 00465610-0046568a
 * Decompiler message: 
 */

uint reviewed_ilt_target_00465610(void)

{
  uint uVar1;
  uint uVar2;
  
  if (((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 8) == 0) &&
     ((*(byte *)((int)&DAT_00578c98 + DAT_005660a4) & 8) == 0)) {
    DAT_00565acc = DAT_00565acc + 1;
    if (DAT_00565fec <= (int)DAT_00565acc) {
      uVar1 = thunk_FUN_004991b0();
      uVar2 = (DAT_00565c74 - DAT_00565d54) + 1;
      DAT_00565acc = 0;
      DAT_00565fec = uVar1 % uVar2 + DAT_00565d54;
      return uVar1 / uVar2;
    }
  }
  else {
    DAT_00565acc = (&DAT_00565d5c)[DAT_0056594c];
    DAT_00565fec = DAT_00565acc * 2;
  }
  return DAT_00565acc;
}

