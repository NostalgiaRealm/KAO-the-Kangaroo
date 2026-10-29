/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a3f8 FUN_0042a3f8
 * Signature and identifiers may be inferred. Body: 0042a3f8-0042a6c8
 * Decompiler message: 
 */

void FUN_0042a3f8(POINT *param_1)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  short sVar4;
  uint uVar5;
  int *piVar6;
  HWND pHVar7;
  HCURSOR pHVar8;
  undefined4 uVar9;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar10;
  uint uVar11;
  int *piVar12;
  byte bVar13;
  LONG LVar14;
  int local_1c;
  bool local_18 [4];
  int local_14;
  int local_10;
  
  bVar13 = 0;
  if (((DAT_0047d778 == '\0') &&
      (uVar5 = DAT_0047d768 - param_1->x, uVar11 = (int)uVar5 >> 0x1f,
      (int)((uVar5 ^ uVar11) - uVar11) < DAT_0047d774)) &&
     (uVar5 = DAT_0047d76c - param_1->y, uVar11 = (int)uVar5 >> 0x1f,
     (int)((uVar5 ^ uVar11) - uVar11) < DAT_0047d774)) {
    return;
  }
  piVar6 = FUN_0042a2d8(param_1,&local_1c,*(char *)((int)DAT_0047d758 + 0x8b),DAT_0047d758);
  if ((DAT_0047d778 == '\0') && (DAT_0047d77c != (int *)0x0)) {
    iVar10 = DAT_0047d76c;
    pHVar7 = GetDesktopWindow();
    FUN_00433b98(DAT_0047d77c,pHVar7,DAT_0047d768,iVar10);
  }
  cVar1 = DAT_0047d778;
  local_18[0] = *(char *)((int)DAT_0047d758 + 0x8b) != '\0';
  if (local_18[0]) {
    DAT_0047d778 = '\x02';
  }
  else {
    DAT_0047d778 = '\x01';
  }
  local_18[0] = local_18[0] && cVar1 != '\0';
  if (piVar6 != (int *)DAT_0047d75c[1]) {
    FUN_0042a328(CONCAT31((int3)((uint)DAT_0047d75c >> 8),1));
    if (DAT_0047d75c == (int *)0x0) {
      return;
    }
    DAT_0047d75c[1] = (int)piVar6;
    DAT_0047d75c[2] = local_1c;
    piVar12 = DAT_0047d75c;
    DAT_0047d75c[3] = param_1->x;
    piVar12[4] = param_1->y;
    FUN_0042a328(0);
    if (DAT_0047d75c == (int *)0x0) {
      return;
    }
  }
  piVar12 = DAT_0047d75c;
  DAT_0047d75c[3] = param_1->x;
  piVar12[4] = param_1->y;
  if (DAT_0047d75c[1] != 0) {
    FUN_0042be60((int *)DAT_0047d75c[1],&param_1->x,&local_14);
    piVar12 = DAT_0047d75c;
    DAT_0047d75c[5] = local_14;
    piVar12[6] = local_10;
  }
  LVar14 = param_1->y;
  bVar2 = FUN_0042a328(CONCAT31((int3)((uint)LVar14 >> 8),2));
  sVar4 = (**(code **)(*DAT_0047d75c + 4))(DAT_0047d75c,bVar2,param_1->x,LVar14);
  if (DAT_0047d77c != (int *)0x0) {
    if ((piVar6 == (int *)0x0) || ((*(byte *)((int)piVar6 + 0x41) & 0x20) != 0)) {
      FUN_00433b54((int)DAT_0047d77c,sVar4);
      if (*(char *)((int)DAT_0047d77c + 0x62) == '\0') {
        LVar14 = param_1->y;
        pHVar7 = GetDesktopWindow();
        FUN_00433b98(DAT_0047d77c,pHVar7,param_1->x,LVar14);
      }
      else {
        FUN_00433c80((int)DAT_0047d77c,param_1->x,param_1->y);
      }
    }
    else {
      FUN_00433cf4((int)DAT_0047d77c);
      pHVar8 = (HCURSOR)FUN_00448620(*(int *)PTR_DAT_0047cdc4,(int)sVar4);
      SetCursor(pHVar8);
    }
  }
  pHVar8 = (HCURSOR)FUN_00448620(*(int *)PTR_DAT_0047cdc4,(int)sVar4);
  SetCursor(pHVar8);
  if (DAT_0047d778 == '\x02') {
    if (piVar6 == (int *)0x0) {
      FUN_00403020((int *)DAT_0047d75c[0xe],DAT_0047d75c,param_1->x);
    }
    else {
      piVar6 = (int *)FUN_0042a364();
      DAT_0047d75c[0x16] = (int)piVar6;
      if (piVar6 == (int *)0x0) {
        uVar3 = FUN_00403020((int *)DAT_0047d75c[1],DAT_0047d75c + 5,extraout_ECX);
        *(undefined1 *)(DAT_0047d75c + 0x15) = uVar3;
      }
      else {
        FUN_0042be60(piVar6,&param_1->x,(int *)local_18);
        uVar3 = FUN_00403020(piVar6,local_18,extraout_ECX_00);
        *(undefined1 *)(DAT_0047d75c + 0x15) = uVar3;
      }
    }
    if ((DAT_0047d75c != (int *)0x0) &&
       (uVar9 = FUN_00407ee0(DAT_0047d75c + 0x11,DAT_0047d75c + 0x17,0x10), (char)uVar9 == '\0')) {
      if ((char)local_1c != '\0') {
        (**(code **)(*DAT_0047d75c + 0x30))();
      }
      (**(code **)(*DAT_0047d75c + 0x2c))();
      piVar6 = DAT_0047d75c + 0x11;
      piVar12 = DAT_0047d75c + 0x17;
      for (iVar10 = 4; iVar10 != 0; iVar10 = iVar10 + -1) {
        *piVar12 = *piVar6;
        piVar6 = piVar6 + (uint)bVar13 * -2 + 1;
        piVar12 = piVar12 + (uint)bVar13 * -2 + 1;
      }
    }
  }
  return;
}

