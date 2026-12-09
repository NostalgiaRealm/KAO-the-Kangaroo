/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10007459 FUN_10007459
 * Signature and identifiers may be inferred. Body: 10007459-10007531
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10007459(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 1) {
    DAT_100debdc = GetVersion();
    iVar1 = FUN_1000857d(1);
    if (iVar1 != 0) {
      _DAT_100debe8 = DAT_100debdc >> 8 & 0xff;
      _DAT_100debe4 = DAT_100debdc & 0xff;
      DAT_100debdc = DAT_100debdc >> 0x10;
      _DAT_100debe0 = _DAT_100debe4 * 0x100 + _DAT_100debe8;
      iVar1 = FUN_1000a31a();
      if (iVar1 != 0) {
        DAT_100e06c0 = GetCommandLineA();
        DAT_100deb58 = FUN_1000a9c8();
        FUN_1000a4b2();
        FUN_1000a77b();
        FUN_1000a6c2();
        FUN_1000a1dc();
        DAT_100deb54 = DAT_100deb54 + 1;
        goto LAB_1000752c;
      }
      FUN_100085da();
    }
LAB_100074b9:
    uVar2 = 0;
  }
  else {
    if (param_2 == 0) {
      if (DAT_100deb54 < 1) goto LAB_100074b9;
      DAT_100deb54 = DAT_100deb54 + -1;
      if (DAT_100dec14 == 0) {
        FUN_1000a22b();
      }
      FUN_1000a66e();
      FUN_1000a36e();
      FUN_100085da();
    }
    else if (param_2 == 3) {
      FUN_1000a406((undefined *)0x0);
    }
LAB_1000752c:
    uVar2 = 1;
  }
  return uVar2;
}

