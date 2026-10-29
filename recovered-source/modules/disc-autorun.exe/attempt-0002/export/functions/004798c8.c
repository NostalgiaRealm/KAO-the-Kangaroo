/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004798c8 FUN_004798c8
 * Signature and identifiers may be inferred. Body: 004798c8-00479b46
 * Decompiler message: 
 */

void FUN_004798c8(int *param_1,undefined4 *param_2)

{
  char *pcVar1;
  char cVar2;
  undefined4 uVar3;
  undefined *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  char *local_50;
  uint *local_4c;
  undefined *local_48;
  char *local_44;
  char *local_40;
  undefined *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  uint *local_2c;
  char *local_28;
  char *local_24;
  undefined4 *local_20;
  undefined1 *local_1c;
  char *local_18;
  undefined *local_10;
  undefined4 *local_c;
  undefined4 *local_8;
  
  local_10 = (undefined *)0x9;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != (undefined *)0x0);
  local_18 = (char *)0x4798e6;
  local_8 = param_2;
  FUN_00403f1c((int)param_2);
  local_1c = &LAB_00479b47;
  local_20 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  local_24 = (char *)0x479903;
  local_18 = &stack0xfffffffc;
  FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_10);
  local_24 = (char *)0x47990e;
  FUN_00408584(local_10,(int *)&local_c);
  local_24 = (char *)0x479919;
  cVar2 = FUN_00458f78(local_8,local_c);
  if (cVar2 == '\0') {
    local_24 = (char *)0x479b20;
    FUN_0044e604((uint *)"File launcher.lng not found!!!");
    local_24 = (char *)0x479b2c;
    FUN_0044a460();
  }
  else {
    local_24 = (char *)0x479928;
    FUN_00478f5c(param_1);
    local_24 = (char *)0x479934;
    FUN_00473620();
    if ((*(int *)PTR_DAT_0047cb24 == 0) && (*PTR_DAT_0047cba8 != '\x01')) {
      local_24 = (char *)0x479a43;
      FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_3c);
      local_24 = (char *)0x479a4e;
      FUN_00408584(local_3c,(int *)&local_38);
      local_24 = local_38;
      local_28 = "data\\";
      local_2c = *(uint **)PTR_DAT_0047caa8;
      local_30 = "_disabled.ini";
      local_34 = (char *)0x479a6f;
      FUN_00403e28((int *)&local_34,4);
      pcVar1 = local_34;
      local_34 = (char *)0x479a77;
      uVar3 = FUN_004084b4(pcVar1);
      if ((char)uVar3 == '\0') {
        local_34 = (char *)0x479ada;
        FUN_00459094(0x479b80,&local_50);
        local_34 = local_50;
        local_38 = " (data\\";
        local_3c = *(undefined **)PTR_DAT_0047caa8;
        local_40 = "_disabled";
        local_44 = ".ini)";
        local_48 = (undefined *)0x479b00;
        FUN_00403e28((int *)&local_4c,5);
        local_48 = (undefined *)0x479b08;
        FUN_0044e604(local_4c);
        local_48 = (undefined *)0x479b14;
        FUN_0044a460();
      }
      else {
        local_34 = (char *)0x479a8a;
        FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_48);
        local_34 = (char *)0x479a95;
        FUN_00408584(local_48,(int *)&local_44);
        local_34 = local_44;
        local_38 = "data\\";
        local_3c = *(undefined **)PTR_DAT_0047caa8;
        local_40 = "_disabled.ini";
        local_44 = (char *)0x479ab6;
        FUN_00403e28((int *)&local_40,4);
        local_44 = (char *)0x479acb;
        FUN_0046e5a0(*(int **)(*(int *)PTR_DAT_0047c9cc + 0x2d0),(undefined4 *)local_40);
      }
    }
    else {
      local_24 = (char *)0x47995b;
      FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_1c);
      local_24 = (char *)0x479966;
      FUN_00408584(local_1c,(int *)&local_18);
      local_24 = local_18;
      local_28 = "data\\";
      local_2c = *(uint **)PTR_DAT_0047caa8;
      local_30 = "_play.ini";
      local_34 = (char *)0x479987;
      FUN_00403e28((int *)&stack0xffffffec,4);
      local_34 = (char *)0x47998f;
      uVar3 = FUN_004084b4(unaff_EBX);
      if ((char)uVar3 == '\0') {
        local_34 = (char *)0x4799f5;
        FUN_00459094(0x479b80,&local_30);
        local_34 = local_30;
        local_38 = " (data\\";
        local_3c = *(undefined **)PTR_DAT_0047caa8;
        local_40 = "_play";
        local_44 = ".ini)";
        local_48 = (undefined *)0x479a1b;
        FUN_00403e28((int *)&local_2c,5);
        local_48 = (undefined *)0x479a23;
        FUN_0044e604(local_2c);
        local_48 = (undefined *)0x479a2f;
        FUN_0044a460();
      }
      else {
        local_34 = (char *)0x4799a2;
        FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_28);
        local_34 = (char *)0x4799ad;
        FUN_00408584(local_28,(int *)&local_24);
        local_34 = local_24;
        local_38 = "data\\";
        local_3c = *(undefined **)PTR_DAT_0047caa8;
        local_40 = "_play.ini";
        local_44 = (char *)0x4799ce;
        FUN_00403e28((int *)&local_20,4);
        local_44 = (char *)0x4799e3;
        FUN_0046e5a0(*(int **)(*(int *)PTR_DAT_0047c9cc + 0x2d0),local_20);
      }
    }
  }
  *in_FS_OFFSET = local_44;
  local_3c = &LAB_00479b4e;
  local_40 = (char *)0x479b46;
  FUN_00403b0c((int *)&local_50,0x13);
  return;
}

