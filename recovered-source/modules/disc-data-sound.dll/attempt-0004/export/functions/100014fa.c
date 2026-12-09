/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100014fa FUN_100014fa
 * Signature and identifiers may be inferred. Body: 100014fa-100015d2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_100014fa(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 1) {
    DAT_10007ef4 = GetVersion();
    iVar1 = FUN_10001fe0(1);
    if (iVar1 != 0) {
      _DAT_10007f00 = DAT_10007ef4 >> 8 & 0xff;
      _DAT_10007efc = DAT_10007ef4 & 0xff;
      DAT_10007ef4 = DAT_10007ef4 >> 0x10;
      _DAT_10007ef8 = _DAT_10007efc * 0x100 + _DAT_10007f00;
      iVar1 = FUN_10002b03();
      if (iVar1 != 0) {
        DAT_10009574 = GetCommandLineA();
        DAT_10007e78 = FUN_100031a5();
        FUN_10002c8f();
        FUN_10002f58();
        FUN_10002e9f();
        FUN_100029e5();
        DAT_10007e74 = DAT_10007e74 + 1;
        goto LAB_100015cd;
      }
      FUN_1000201c();
    }
LAB_1000155a:
    uVar2 = 0;
  }
  else {
    if (param_2 == 0) {
      if (DAT_10007e74 < 1) goto LAB_1000155a;
      DAT_10007e74 = DAT_10007e74 + -1;
      if (DAT_10007f2c == 0) {
        FUN_10002a23();
      }
      FUN_10002e4b();
      FUN_10002b57();
      FUN_1000201c();
    }
    else if (param_2 == 3) {
      FUN_10002bef((LPVOID)0x0);
    }
LAB_100015cd:
    uVar2 = 1;
  }
  return uVar2;
}

