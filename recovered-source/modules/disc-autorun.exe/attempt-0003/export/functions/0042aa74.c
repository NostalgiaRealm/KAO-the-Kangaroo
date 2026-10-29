/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042aa74 FUN_0042aa74
 * Signature and identifiers may be inferred. Body: 0042aa74-0042ac99;0042acce-0042acd2
 * Decompiler message: 
 */

void FUN_0042aa74(char param_1)

{
  int *piVar1;
  char cVar2;
  bool bVar3;
  undefined4 uVar4;
  undefined3 extraout_var;
  int *piVar5;
  uint uVar6;
  undefined4 extraout_ECX;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_18;
  int local_14;
  undefined3 uVar7;
  
  puStack_20 = &stack0xfffffffc;
  puStack_2c = &stack0xfffffffc;
  piVar8 = (int *)0x0;
  if ((DAT_0047d75c == (int *)0x0) || ((char)DAT_0047d75c[0xc] != '\0')) {
    return;
  }
  puStack_24 = &LAB_0042acc7;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  piVar1 = DAT_0047d75c;
  puStack_30 = &LAB_0042ac9a;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  *(undefined1 *)(DAT_0047d75c + 0xc) = 1;
  FUN_00429a08(DAT_0047d75c,DAT_0047d764);
  if (DAT_0047d778 == '\x02') {
    piVar8 = (int *)FUN_00402fd4(DAT_0047d75c,(int)&PTR_FUN_00427808);
    (**(code **)(*piVar8 + 0x30))();
    *(bool *)(piVar8 + 0x1b) = piVar8[1] == 0;
  }
  if (DAT_0047d75c[1] == 0) {
LAB_0042ab43:
    local_18 = DAT_0047d75c[3];
    local_14 = DAT_0047d75c[4];
  }
  else {
    uVar4 = FUN_00402fbc((int *)DAT_0047d75c[1],(int)&PTR_FUN_00428278);
    if ((char)uVar4 == '\0') goto LAB_0042ab43;
    local_18 = DAT_0047d75c[5];
    local_14 = DAT_0047d75c[6];
  }
  cVar2 = FUN_0042aa04();
  if (cVar2 != '\0') {
    if ((DAT_0047d778 == '\x02') && ((char)piVar8[0x1b] != '\0')) {
LAB_0042ab82:
      if (param_1 != '\0') {
        cVar2 = '\x01';
        goto LAB_0042ab8e;
      }
    }
    else if (DAT_0047d778 != '\0') {
      bVar3 = FUN_0042a328(CONCAT31(extraout_var,1));
      if (bVar3) goto LAB_0042ab82;
    }
  }
  cVar2 = '\0';
LAB_0042ab8e:
  if (DAT_0047d778 == '\x02') {
    if ((cVar2 != '\0') && ((char)piVar8[0x1b] != '\0')) {
      piVar5 = FUN_00441ec4((int *)piVar8[0xe]);
      if ((piVar5 != (int *)0x0) && (piVar5[0x82] == piVar8[0xe])) {
        FUN_004458bc(piVar5,(int *)0x0,extraout_ECX);
      }
      FUN_0042d260(DAT_0047d758,0xb03a,0,DAT_0047d75c);
    }
  }
  else if (DAT_0047d77c == 0) {
    SetCursor(DAT_0047d770);
  }
  else {
    FUN_00433cf4(DAT_0047d77c);
  }
  DAT_0047d758 = 0;
  DAT_0047d75c = (int *)0x0;
  if (piVar1[1] != 0) {
    uVar7 = (undefined3)((uint)piVar1 >> 8);
    uVar6 = CONCAT31(uVar7,3);
    if (cVar2 == '\0') {
      uVar6 = CONCAT31(uVar7,4);
      piVar1[3] = 0;
      piVar1[4] = 0;
      local_18 = 0;
      local_14 = 0;
    }
    FUN_0042a230((HWND)piVar1[2],uVar6,piVar1,piVar1 + 3,piVar1[1]);
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0042aca1;
  puStack_30 = (undefined1 *)0x42ac6c;
  FUN_00402e44(DAT_0047d784);
  DAT_0047d784 = (int *)0x0;
  *(undefined1 *)(piVar1 + 0xc) = 0;
  puStack_30 = (undefined1 *)local_14;
  uStack_34 = CONCAT31((int3)((uint)local_14 >> 8),cVar2);
  (**(code **)*piVar1)(piVar1,piVar1[1],local_18);
  DAT_0047d75c = (int *)0x0;
  return;
}

