/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10012a47 FUN_10012a47
 * Signature and identifiers may be inferred. Body: 10012a47-10012bcd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10012a47(uint *param_1,int param_2)

{
  byte *pbVar1;
  uint *puVar2;
  int iVar3;
  byte *pbVar4;
  size_t sVar5;
  uint *lpName;
  byte *pbVar6;
  bool bVar7;
  
  if (param_1 == (uint *)0x0) {
    return 0xffffffff;
  }
  puVar2 = (uint *)FUN_10012fbc((byte *)param_1,0x3d);
  if (puVar2 == (uint *)0x0) {
    return 0xffffffff;
  }
  if (param_1 == puVar2) {
    return 0xffffffff;
  }
  bVar7 = *(byte *)((int)puVar2 + 1) == 0;
  if (DAT_100debf8 == DAT_100debfc) {
    DAT_100debf8 = (byte *)FUN_10012c26((int *)DAT_100debf8);
  }
  if (DAT_100debf8 == (byte *)0x0) {
    if ((param_2 == 0) || (DAT_100dec00 == (undefined4 *)0x0)) {
      if (bVar7) {
        return 0;
      }
      DAT_100debf8 = _malloc(4);
      if (DAT_100debf8 == (byte *)0x0) {
        return 0xffffffff;
      }
      pbVar4 = DAT_100debf8 + 1;
      pbVar6 = DAT_100debf8 + 2;
      pbVar1 = DAT_100debf8 + 3;
      DAT_100debf8[0] = 0;
      *pbVar4 = 0;
      *pbVar6 = 0;
      *pbVar1 = 0;
      if (DAT_100dec00 == (undefined4 *)0x0) {
        DAT_100dec00 = _malloc(4);
        if (DAT_100dec00 == (undefined4 *)0x0) {
          return 0xffffffff;
        }
        *DAT_100dec00 = 0;
      }
    }
    else {
      iVar3 = FUN_10012731();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
    }
  }
  pbVar4 = DAT_100debf8;
  iVar3 = FUN_10012bce((uchar *)param_1,(int)puVar2 - (int)param_1);
  if ((iVar3 < 0) || (*(int *)pbVar4 == 0)) {
    if (bVar7) {
      return 0;
    }
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    pbVar4 = FUN_10012c8d(pbVar4,(uint *)(iVar3 * 4 + 8));
    if (pbVar4 == (byte *)0x0) {
      return 0xffffffff;
    }
    *(uint **)(pbVar4 + iVar3 * 4) = param_1;
    pbVar6 = pbVar4 + iVar3 * 4 + 4;
    pbVar6[0] = 0;
    pbVar6[1] = 0;
    pbVar6[2] = 0;
    pbVar6[3] = 0;
  }
  else {
    if (!bVar7) {
      *(uint **)(pbVar4 + iVar3 * 4) = param_1;
      goto LAB_10012b7b;
    }
    pbVar6 = pbVar4 + iVar3 * 4;
    FUN_10007370(*(undefined **)(pbVar4 + iVar3 * 4));
    for (; *(int *)pbVar6 != 0; pbVar6 = pbVar6 + 4) {
      iVar3 = iVar3 + 1;
      *(int *)pbVar6 = *(int *)(pbVar6 + 4);
    }
    pbVar4 = FUN_10012c8d(pbVar4,(uint *)(iVar3 << 2));
    if (pbVar4 == (byte *)0x0) goto LAB_10012b7b;
  }
  DAT_100debf8 = pbVar4;
LAB_10012b7b:
  if (param_2 != 0) {
    sVar5 = _strlen((char *)param_1);
    lpName = _malloc(sVar5 + 2);
    if (lpName != (uint *)0x0) {
      FUN_1000b680(lpName,param_1);
      pbVar4 = (byte *)(((int)lpName - (int)param_1) + (int)puVar2);
      *pbVar4 = 0;
      SetEnvironmentVariableA((LPCSTR)lpName,(LPCSTR)(~-(uint)bVar7 & (uint)(pbVar4 + 1)));
      FUN_10007370((undefined *)lpName);
    }
  }
  return 0;
}

