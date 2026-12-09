/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401636 thunk_FUN_0041b2b0
 * Signature and identifiers may be inferred. Body: 00401636-0040163a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041b2b0(undefined4 *param_1)

{
  undefined4 uStack_74;
  float fStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_34;
  
  if (0 < DAT_00566b74) {
    uStack_34 = 0xfe;
    uStack_68 = *param_1;
    uStack_64 = param_1[1];
    uStack_60 = param_1[2];
    thunk_FUN_004764e0(0xf,&uStack_68,0,0);
    _DAT_00523618 = *param_1;
    _DAT_00523620 = param_1[2];
    _DAT_0052361c = (float)param_1[1] + 120.0;
    DAT_00523641 = 1;
    DAT_00523628 = 0xb;
    DAT_00523643 = 0;
    uStack_74 = _DAT_00523618;
    fStack_70 = _DAT_0052361c;
    uStack_6c = _DAT_00523620;
    DAT_00523640 = thunk_FUN_00444650(&uStack_74);
    DAT_0052363c = fStack_70;
    if (DAT_00578d58 == 0) {
      DAT_00566b74 = DAT_00566b74 + -1;
    }
  }
  return;
}

