/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401dbb thunk_FUN_00406b00
 * Signature and identifiers may be inferred. Body: 00401dbb-00401dbf
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00406b00(undefined4 param_1)

{
  undefined4 uVar1;
  
  if (DAT_005ccf78 != 0) {
    if (DAT_004e4c98 != 0) {
      DAT_004e4c98 = 0;
      (**(code **)(*DAT_0050bdc8 + 0x48))(DAT_0050bdc8);
      (**(code **)(*DAT_0050bdc8 + 0x34))(DAT_0050bdc8,0);
      if (DAT_005ccf7c == 2) {
        (**(code **)(*DAT_004e4c94 + 0x48))(DAT_004e4c94);
        (**(code **)(*DAT_004e4c94 + 0x34))(DAT_004e4c94,0);
      }
    }
    DAT_004e4c9c = 0;
    uVar1 = __ftol();
    if (DAT_005ccf78 != 0) {
      (**(code **)(*DAT_0050bdc8 + 0x3c))(DAT_0050bdc8,uVar1);
      if (DAT_005ccf7c == 2) {
        (**(code **)(*DAT_004e4c94 + 0x3c))(DAT_004e4c94,uVar1);
      }
    }
    _DAT_0050bdb0 = param_1;
    _DAT_0050bdc4 = param_1;
    _DAT_0050bdbc = 0;
    _DAT_0050bda8 = 0;
    _DAT_0050bdb8 = 0;
    DAT_0050bda4 = 0;
    _DAT_0050bdb4 = 0;
    DAT_0050bda0 = 0;
    thunk_FUN_004068b0(DAT_004e4870,&DAT_004e4ca0,20000,0,0x3f800000);
    thunk_FUN_0049cb60(DAT_0050bdc8,0,&DAT_004e4ca0,40000);
    (**(code **)(*DAT_0050bdc8 + 0x30))(DAT_0050bdc8,0,0,1);
    (**(code **)(*DAT_0050bdc8 + 0x40))(DAT_0050bdc8,0xffffd8f0);
    if (DAT_005ccf7c == 2) {
      thunk_FUN_004068b0(DAT_004e488c,&DAT_004e4ca0,20000,1,0x3f800000);
      thunk_FUN_0049cb60(DAT_004e4c94,0,&DAT_004e4ca0,40000);
      (**(code **)(*DAT_004e4c94 + 0x30))(DAT_004e4c94,0,0,1);
      (**(code **)(*DAT_004e4c94 + 0x40))(DAT_004e4c94,10000);
    }
    DAT_004e4c98 = 1;
  }
  return;
}

