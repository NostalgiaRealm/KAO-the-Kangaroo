/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100032f0 FUN_100032f0
 * Signature and identifiers may be inferred. Body: 100032f0-100033c8
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_100032f0(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 1) {
    DAT_1000a588 = GetVersion();
    iVar1 = FUN_1000492d(1);
    if (iVar1 != 0) {
      _DAT_1000a594 = DAT_1000a588 >> 8 & 0xff;
      _DAT_1000a590 = DAT_1000a588 & 0xff;
      DAT_1000a588 = DAT_1000a588 >> 0x10;
      _DAT_1000a58c = _DAT_1000a590 * 0x100 + _DAT_1000a594;
      iVar1 = FUN_10005332();
      if (iVar1 != 0) {
        DAT_1000bc64 = GetCommandLineA();
        DAT_1000a570 = FUN_100059d4();
        FUN_100054be();
        FUN_10005787();
        FUN_100056ce();
        FUN_10003861();
        DAT_1000a56c = DAT_1000a56c + 1;
        goto LAB_100033c3;
      }
      FUN_10004969();
    }
LAB_10003350:
    uVar2 = 0;
  }
  else {
    if (param_2 == 0) {
      if (DAT_1000a56c < 1) goto LAB_10003350;
      DAT_1000a56c = DAT_1000a56c + -1;
      if (DAT_1000a5c0 == 0) {
        FUN_1000389f();
      }
      FUN_1000567a();
      FUN_10005386();
      FUN_10004969();
    }
    else if (param_2 == 3) {
      FUN_1000541e((LPVOID)0x0);
    }
LAB_100033c3:
    uVar2 = 1;
  }
  return uVar2;
}

