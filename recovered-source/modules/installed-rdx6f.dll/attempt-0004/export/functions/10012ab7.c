/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012ab7 FUN_10012ab7
 * Signature and identifiers may be inferred. Body: 10012ab7-10012c3d
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10012ab7(uint *param_1,int param_2)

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
  puVar2 = (uint *)FUN_1001302c((byte *)param_1,0x3d);
  if (puVar2 == (uint *)0x0) {
    return 0xffffffff;
  }
  if (param_1 == puVar2) {
    return 0xffffffff;
  }
  bVar7 = *(byte *)((int)puVar2 + 1) == 0;
  if (DAT_100debf0 == DAT_100debf4) {
    DAT_100debf0 = (byte *)FUN_10012c96((int *)DAT_100debf0);
  }
  if (DAT_100debf0 == (byte *)0x0) {
    if ((param_2 == 0) || (DAT_100debf8 == (undefined4 *)0x0)) {
      if (bVar7) {
        return 0;
      }
      DAT_100debf0 = _malloc(4);
      if (DAT_100debf0 == (byte *)0x0) {
        return 0xffffffff;
      }
      pbVar4 = DAT_100debf0 + 1;
      pbVar6 = DAT_100debf0 + 2;
      pbVar1 = DAT_100debf0 + 3;
      DAT_100debf0[0] = 0;
      *pbVar4 = 0;
      *pbVar6 = 0;
      *pbVar1 = 0;
      if (DAT_100debf8 == (undefined4 *)0x0) {
        DAT_100debf8 = _malloc(4);
        if (DAT_100debf8 == (undefined4 *)0x0) {
          return 0xffffffff;
        }
        *DAT_100debf8 = 0;
      }
    }
    else {
      iVar3 = FUN_100127a1();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
    }
  }
  pbVar4 = DAT_100debf0;
  iVar3 = FUN_10012c3e((uchar *)param_1,(int)puVar2 - (int)param_1);
  if ((iVar3 < 0) || (*(int *)pbVar4 == 0)) {
    if (bVar7) {
      return 0;
    }
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    pbVar4 = FUN_10012cfd(pbVar4,(uint *)(iVar3 * 4 + 8));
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
      goto LAB_10012beb;
    }
    pbVar6 = pbVar4 + iVar3 * 4;
    FUN_100073e0(*(undefined **)(pbVar4 + iVar3 * 4));
    for (; *(int *)pbVar6 != 0; pbVar6 = pbVar6 + 4) {
      iVar3 = iVar3 + 1;
      *(int *)pbVar6 = *(int *)(pbVar6 + 4);
    }
    pbVar4 = FUN_10012cfd(pbVar4,(uint *)(iVar3 << 2));
    if (pbVar4 == (byte *)0x0) goto LAB_10012beb;
  }
  DAT_100debf0 = pbVar4;
LAB_10012beb:
  if (param_2 != 0) {
    sVar5 = _strlen((char *)param_1);
    lpName = _malloc(sVar5 + 2);
    if (lpName != (uint *)0x0) {
      FUN_1000b6f0(lpName,param_1);
      pbVar4 = (byte *)(((int)lpName - (int)param_1) + (int)puVar2);
      *pbVar4 = 0;
      SetEnvironmentVariableA((LPCSTR)lpName,(LPCSTR)(~-(uint)bVar7 & (uint)(pbVar4 + 1)));
      FUN_100073e0((undefined *)lpName);
    }
  }
  return 0;
}

