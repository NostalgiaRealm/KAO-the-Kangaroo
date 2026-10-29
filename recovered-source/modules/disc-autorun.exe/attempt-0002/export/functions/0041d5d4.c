/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041d5d4 FUN_0041d5d4
 * Signature and identifiers may be inferred. Body: 0041d5d4-0041d86a
 * Decompiler message: 
 */

void FUN_0041d5d4(int *param_1,int *param_2,char param_3)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  HGDIOBJ pvVar4;
  int local_43c;
  uint local_438;
  int local_434;
  HGDIOBJ local_430;
  undefined1 local_42c [10];
  int local_422;
  undefined4 local_41e;
  undefined2 local_41a;
  undefined2 local_418;
  undefined2 local_416;
  undefined2 local_414;
  tagPALETTEENTRY local_412 [256];
  
  if (*(int **)(param_1[8] + 0x6c) == (int *)0x0) {
    FUN_0041c6c0((int)param_1);
    iVar1 = param_1[8];
    local_43c = 0;
    if (*(HANDLE *)(iVar1 + 0x14) != (HANDLE)0x0) {
      FUN_00419160(*(HANDLE *)(iVar1 + 0x14),&local_434,&local_43c,*(uint *)(iVar1 + 0x50));
      if (*(char *)(iVar1 + 0x70) != '\0') {
        local_434 = 0xc;
        if (*(ushort *)(iVar1 + 0x3e) < 9) {
          local_434 = (1 << ((byte)*(ushort *)(iVar1 + 0x3e) & 0x1f)) * 3 + 0xc;
        }
      }
      local_43c = local_43c + local_434 + 0xe;
      FUN_00402abc((undefined4 *)local_42c,0xe,0);
      local_42c._0_2_ = 0x4d42;
      piVar3 = (int *)FUN_0041c4a0(param_1);
      FUN_00417ff8(piVar3,1);
      pvVar4 = SelectObject(*(HDC *)(param_1[9] + 4),*(HGDIOBJ *)(iVar1 + 0x14));
      local_430 = (HGDIOBJ)FUN_0041831c((int)pvVar4);
      local_438 = GetDIBColorTable(*(HDC *)(param_1[9] + 4),0,0x100,(RGBQUAD *)local_412);
      SelectObject(*(HDC *)(param_1[9] + 4),local_430);
      uVar2 = *(uint *)(iVar1 + 0x50);
      if ((uVar2 != 0) && (uVar2 < local_438)) {
        local_438 = uVar2;
      }
      if ((((*(char *)(iVar1 + 0x70) == '\0') && (local_438 == 0)) && (*(int *)(iVar1 + 0x10) != 0))
         && (*(char *)(iVar1 + 0x71) == '\0')) {
        local_438 = FUN_00418ab0(*(HPALETTE *)(iVar1 + 0x10),local_412,0xff);
        if (8 < *(ushort *)(iVar1 + 0x3e)) {
          local_43c = local_43c + local_438 * 4;
          local_434 = local_434 + local_438 * 4;
        }
      }
      local_42c._2_4_ = local_43c;
      local_422 = local_434 + 0xe;
    }
    if (param_3 != '\0') {
      FUN_0041140c(param_2,&local_43c,4);
    }
    if (local_43c != 0) {
      FUN_0041b61c(iVar1 + 0x18);
      if (local_438 != 0) {
        if ((*(uint *)(iVar1 + 0x50) == 0) || (*(uint *)(iVar1 + 0x50) != local_438)) {
          *(uint *)(iVar1 + 0x50) = local_438;
        }
        if (*(char *)(iVar1 + 0x70) != '\0') {
          FUN_0041878c((int)local_412,(int *)&local_438);
        }
      }
      if (*(char *)(iVar1 + 0x70) == '\0') {
        FUN_0041140c(param_2,local_42c,0xe);
        FUN_0041140c(param_2,iVar1 + 0x30,0x28);
        if ((8 < *(ushort *)(iVar1 + 0x3e)) && ((*(byte *)(iVar1 + 0x40) & 3) != 0)) {
          FUN_0041140c(param_2,iVar1 + 0x58,0xc);
        }
      }
      else {
        local_41e = 0xc;
        local_41a = *(undefined2 *)(iVar1 + 0x34);
        local_418 = *(undefined2 *)(iVar1 + 0x38);
        local_416 = 1;
        local_414 = *(undefined2 *)(iVar1 + 0x3e);
        FUN_0041140c(param_2,local_42c,0xe);
        FUN_0041140c(param_2,&local_41e,0xc);
      }
      FUN_0041140c(param_2,local_412,(byte)(&DAT_0047b5d4)[*(byte *)(iVar1 + 0x70)] * local_438);
      FUN_0041140c(param_2,*(undefined4 *)(iVar1 + 0x2c),*(int *)(iVar1 + 0x44));
    }
  }
  else {
    local_43c = FUN_0041139c(*(int **)(param_1[8] + 0x6c));
    if (param_3 != '\0') {
      FUN_0041140c(param_2,&local_43c,4);
    }
    (**(code **)(*param_2 + 8))(param_2,*(undefined4 *)(*(int *)(param_1[8] + 0x6c) + 4),local_43c);
  }
  return;
}

