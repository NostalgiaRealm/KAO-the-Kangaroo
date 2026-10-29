/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10003fc5 FUN_10003fc5
 * Signature and identifiers may be inferred. Body: 10003fc5-1000413c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_10003fc5(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  undefined3 extraout_var;
  ushort uVar5;
  
  DAT_10015710 = DAT_10015710 + 1;
  uVar2 = FUN_10003483((uint *)&DAT_10015f54);
  if (DAT_10015770 == 0) {
    uVar2 = uVar2 & 0xffff0000;
  }
  else {
    iVar3 = FUN_1000a8c5();
    uVar2 = 0;
    if (iVar3 != 0) {
      uVar2 = FUN_10005b81();
    }
    if (((DAT_1001576c == 0) && (DAT_10015764 == 1)) && (DAT_10015768 == 0)) {
      DAT_10015768 = 1;
      uVar2 = FUN_1000835f();
      _DAT_10015898 = (uint)DAT_10015890 + _DAT_10015894;
      DAT_1001576c = 1;
      uVar2 = uVar2 & 0xffff0000;
    }
    else if (DAT_1001574c == 0) {
      DAT_1001575c = FUN_10002cfd();
      if (DAT_1001575c != 0) {
        puVar4 = (uint *)FUN_100026ee((ushort *)&DAT_10015f58);
        FUN_10003483(puVar4);
      }
      uVar2 = FUN_10002a15();
      if (uVar2 == 0) {
        FUN_10003483((uint *)&DAT_10015f68);
        bVar1 = FUN_1000413d();
        uVar5 = (ushort)((uint3)extraout_var >> 8);
        if (CONCAT31(extraout_var,bVar1) == 0) {
          uVar2 = (uint)uVar5 << 0x10;
        }
        else {
          DAT_1001574c = 1;
          uVar2 = (uint)uVar5 << 0x10;
        }
      }
      else {
        uVar2 = uVar2 & 0xffff0000;
      }
    }
    else {
      if (DAT_100156fc == 0) {
        uVar2 = ExitWindowsEx(0,0xffffffff);
      }
      if ((DAT_10015750 == 1) && (DAT_10015748 == 0)) {
        uVar2 = FUN_10004371();
        if (uVar2 == 0) {
          uVar2 = FUN_10003483((uint *)&DAT_10015f6c);
          DAT_10015748 = 1;
        }
      }
      uVar2 = uVar2 & 0xffff0000;
    }
  }
  return uVar2;
}

