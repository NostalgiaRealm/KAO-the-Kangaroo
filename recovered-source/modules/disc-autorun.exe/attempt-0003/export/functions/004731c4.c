/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004731c4 reviewed_launcher_004731c4
 * Signature and identifiers may be inferred. Body: 004731c4-004734ac
 * Decompiler message: 
 */

void reviewed_launcher_004731c4(int *param_1,uint *param_2)

{
  undefined4 uVar1;
  int extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 unaff_EBX;
  undefined *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined *puStack_44;
  char *pcStack_40;
  undefined *puStack_3c;
  int iStack_38;
  uint *puStack_34;
  char *pcStack_30;
  int iStack_2c;
  uint *puStack_28;
  undefined *puStack_24;
  undefined1 *puStack_20;
  undefined *puStack_14;
  int iStack_10;
  undefined *puStack_c;
  uint *puStack_8;
  
  puStack_14 = (undefined *)0x7;
  do {
    puStack_c = (undefined *)0x0;
    puStack_14 = puStack_14 + -1;
  } while (puStack_14 != (undefined *)0x0);
  LOCK();
  UNLOCK();
  puStack_20 = (undefined1 *)0x4731e9;
  puStack_8 = param_2;
  FUN_00403f1c((int)param_2);
  puStack_24 = &UNK_004734ad;
  puStack_28 = (uint *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_28;
  uVar2 = true;
  iStack_2c = 0x47320c;
  puStack_20 = &stack0xfffffffc;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_QUIT");
  if ((bool)uVar2) {
    iStack_2c = 0x473215;
    FUN_00447120(param_1,extraout_EDX,extraout_ECX);
  }
  iStack_2c = 0x473222;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_WWW");
  if ((bool)uVar2) {
    iStack_2c = 0x47322b;
    func_0x004735e8(param_1);
  }
  iStack_2c = 0x473238;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_UNINSTALL");
  if ((bool)uVar2) {
    iStack_2c = 0x473241;
    func_0x00473b10(param_1);
  }
  iStack_2c = 0x47324e;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_CONFIGURE");
  if ((bool)uVar2) {
    iStack_2c = 0x473257;
    func_0x00473e24(param_1);
  }
  iStack_2c = 0x473264;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_README");
  if ((bool)uVar2) {
    iStack_2c = 0x47326d;
    func_0x00473e4c(param_1);
  }
  iStack_2c = 0x47327a;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_INSTALL");
  uVar3 = 0;
  if ((bool)uVar2) {
    iStack_2c = 0x47328f;
    FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_14);
    iStack_2c = 0x47329a;
    FUN_00408584(puStack_14,&iStack_10);
    iStack_2c = iStack_10;
    pcStack_30 = "Install\\";
    puStack_34 = (uint *)0x473568;
    iStack_38 = 0x4732b4;
    FUN_00403e28((int *)&puStack_c,3);
    iStack_38 = 0x4732bc;
    uVar1 = FUN_004084b4(puStack_c);
    uVar3 = (char)uVar1 == '\0';
    if ((bool)uVar3) {
      iStack_38 = 0x473357;
      FUN_00459094(0x47358c,&iStack_2c);
      iStack_38 = iStack_2c;
      puStack_3c = &UNK_004735a4;
      pcStack_40 = "SETUP.EXE";
      puStack_44 = &UNK_004735b0;
      FUN_00403e28((int *)&puStack_28,4);
      FUN_0044e604(puStack_28);
    }
    else {
      iStack_38 = 0x4732cf;
      func_0x004717a0(param_1[0xb6]);
      uVar3 = (int *)(param_1[0xb6] + 0x28) == (int *)0x0;
      iStack_38 = 0x4732e2;
      FUN_00403b3c((int *)(param_1[0xb6] + 0x28),(undefined4 *)"SETUP.EXE");
      iStack_38 = 0x4732f1;
      FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&stack0xffffffe4);
      iStack_38 = 0x4732fc;
      FUN_00408584(unaff_ESI,(int *)&stack0xffffffe8);
      iStack_38 = 0x473309;
      FUN_00403d70((int *)&stack0xffffffe8,(undefined4 *)"Install");
      iStack_38 = 0x473317;
      func_0x004716a0(param_1[0xb6],unaff_EBX);
      *(undefined1 *)(param_1[0xb6] + 0x38) = 1;
      iStack_38 = 0x473326;
      func_0x00471490();
      iStack_38 = 0x473335;
      FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_24);
      iStack_38 = 0x473340;
      FUN_00408584(puStack_24,(int *)&puStack_20);
      iStack_38 = 0x473348;
      func_0x004086ac(puStack_20);
    }
    func_0x0044d36c(param_1[0xb7],1);
  }
  iStack_2c = 0x473398;
  FUN_00403e78(puStack_8,(uint *)"BUTTON_PLAY");
  if ((bool)uVar3) {
    iStack_2c = 0x4733b1;
    FUN_00403db4((int *)&pcStack_30,DAT_0047d8e0,(undefined4 *)&UNK_004735d0);
    iStack_2c = 0x4733b9;
    uVar1 = FUN_004084b4(pcStack_30);
    if ((char)uVar1 == '\0') {
      iStack_2c = 0x4733ca;
      FUN_00459094(0x47358c,&iStack_38);
      iStack_2c = iStack_38;
      pcStack_30 = " (";
      puStack_34 = (uint *)&UNK_004735d0;
      puStack_28 = (uint *)&UNK_004735b0;
      puStack_3c = (undefined *)0x4733e9;
      FUN_00403e28((int *)&puStack_34,4);
      puStack_3c = (undefined *)0x4733f1;
      FUN_0044e604(puStack_34);
    }
    else if (DAT_0047d8e0 != (undefined4 *)0x0) {
      iStack_2c = 0x473416;
      FUN_00403db4((int *)&puStack_3c,DAT_0047d8e0,(undefined4 *)&UNK_004735e0);
      iStack_2c = 0x47341e;
      uVar1 = FUN_004084b4(puStack_3c);
      if ((char)uVar1 == '\0') {
        iStack_2c = 0x473430;
        FUN_00476874(*(int *)PTR_DAT_0047cde4,1);
      }
      else {
        iStack_2c = 0x47343d;
        func_0x004717a0(param_1[0xb6]);
        iStack_2c = 0x473450;
        FUN_00403b3c((int *)(param_1[0xb6] + 0x28),(undefined4 *)&UNK_004735d0);
        iStack_2c = 0x473461;
        func_0x004716a0(param_1[0xb6],DAT_0047d8e0);
        *(undefined1 *)(param_1[0xb6] + 0x38) = 1;
        iStack_2c = 0x473470;
        func_0x00471490();
        iStack_2c = 0x47347f;
        FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_44);
        iStack_2c = 0x47348a;
        FUN_00408584(puStack_44,(int *)&pcStack_40);
        iStack_2c = 0x473492;
        func_0x004086ac(pcStack_40);
      }
    }
  }
  *in_FS_OFFSET = puStack_28;
  puStack_20 = &UNK_004734b4;
  puStack_24 = (undefined *)0x4734ac;
  FUN_00403b0c((int *)&puStack_44,0x10);
  return;
}

