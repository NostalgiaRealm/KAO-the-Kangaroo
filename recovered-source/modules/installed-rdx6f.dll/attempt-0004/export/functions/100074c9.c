/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100074c9 FUN_100074c9
 * Signature and identifiers may be inferred. Body: 100074c9-100075a1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_100074c9(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 1) {
    DAT_100debd4 = GetVersion();
    iVar1 = FUN_100085ed(1);
    if (iVar1 != 0) {
      _DAT_100debe0 = DAT_100debd4 >> 8 & 0xff;
      _DAT_100debdc = DAT_100debd4 & 0xff;
      DAT_100debd4 = DAT_100debd4 >> 0x10;
      _DAT_100debd8 = _DAT_100debdc * 0x100 + _DAT_100debe0;
      iVar1 = FUN_1000a38a();
      if (iVar1 != 0) {
        DAT_100e06a0 = GetCommandLineA();
        DAT_100deb50 = FUN_1000aa38();
        FUN_1000a522();
        FUN_1000a7eb();
        FUN_1000a732();
        FUN_1000a24c();
        DAT_100deb4c = DAT_100deb4c + 1;
        goto LAB_1000759c;
      }
      FUN_1000864a();
    }
LAB_10007529:
    uVar2 = 0;
  }
  else {
    if (param_2 == 0) {
      if (DAT_100deb4c < 1) goto LAB_10007529;
      DAT_100deb4c = DAT_100deb4c + -1;
      if (DAT_100dec0c == 0) {
        FUN_1000a29b();
      }
      FUN_1000a6de();
      FUN_1000a3de();
      FUN_1000864a();
    }
    else if (param_2 == 3) {
      FUN_1000a476((undefined *)0x0);
    }
LAB_1000759c:
    uVar2 = 1;
  }
  return uVar2;
}

