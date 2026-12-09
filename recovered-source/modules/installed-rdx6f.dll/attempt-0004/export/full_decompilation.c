/* Ghidra-generated inspection pseudocode, not original source or a buildable reconstruction. module=installed-rdx6f.dll sha256=7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f */
/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001005 thunk_FUN_10002e70
 * Signature and identifiers may be inferred. Body: 10001005-10001009
 * Decompiler message: 
 */

undefined4 thunk_FUN_10002e70(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  if (*(int *)(param_1 + 0x4c) == 0x40) {
    if (((*(int *)(param_1 + 0x54) == *(int *)(param_2 + 0x2f94)) &&
        (*(uint *)(param_2 + 0xa0) < 0x95)) &&
       (uVar2 = *(uint *)(param_1 + 0xc), uVar2 <= *(uint *)(param_2 + 0x2fb8))) {
      uVar3 = *(ushort *)(param_1 + 8) * uVar2 * *(int *)(param_1 + 0x54) >> 3;
      iVar4 = *(ushort *)(param_1 + 8) * uVar2 * 2;
      if (iVar4 + uVar3 * 2 < *(uint *)(param_2 + 0x2f98)) {
        iVar1 = *(uint *)(param_2 + 0xa0) * 0x50 + param_2;
        *(undefined4 *)(iVar1 + 0xf8) = 0;
        if (iVar4 + uVar3 * 3 < *(uint *)(param_2 + 0x2f98)) {
          *(undefined4 *)(iVar1 + 0xf8) = 1;
        }
        *(undefined4 *)(iVar1 + 0xf8) = 1;
        *(uint *)(iVar1 + 0xac) = (uint)*(ushort *)(param_1 + 0xc);
        *(uint *)(iVar1 + 0xb4) = (uint)*(ushort *)(param_1 + 8);
        *(uint *)(iVar1 + 0xb8) = (uint)*(byte *)(param_1 + 0x54);
        *(undefined4 *)(iVar1 + 0xb0) = *(undefined4 *)(param_1 + 0x10);
        puVar5 = (undefined4 *)(param_1 + 0x48);
        puVar6 = (undefined4 *)(iVar1 + 0xd4);
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        *(undefined4 *)(iVar1 + 0xf4) = 0;
        thunk_FUN_10003320(*(uint *)(param_1 + 0x58),(int *)(iVar1 + 0xbc),(int *)(iVar1 + 200));
        thunk_FUN_10003320(*(uint *)(param_1 + 0x5c),(int *)(iVar1 + 0xc0),(int *)(iVar1 + 0xcc));
        thunk_FUN_10003320(*(uint *)(param_1 + 0x60),(int *)(iVar1 + 0xc4),(int *)(iVar1 + 0xd0));
        *(int *)(param_2 + 0xa0) = *(int *)(param_2 + 0xa0) + 1;
      }
    }
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000100a thunk_FUN_100061a0
 * Signature and identifiers may be inferred. Body: 1000100a-1000100e
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100061a0(int param_1)

{
  int *piVar1;
  code *pcVar2;
  
  if ((&DAT_10031d44)[param_1 * 0x8d] == 0) {
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  if (*(undefined **)(&DAT_10031d38 + param_1 * 0x234) != (undefined *)0x0) {
    FUN_100073e0(*(undefined **)(&DAT_10031d38 + param_1 * 0x234));
  }
  if (*(undefined **)(&DAT_10031d3c + param_1 * 0x234) != (undefined *)0x0) {
    FUN_100073e0(*(undefined **)(&DAT_10031d3c + param_1 * 0x234));
  }
  piVar1 = (int *)(&DAT_10031d30)[param_1 * 0x8d];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    (&DAT_10031d30)[param_1 * 0x8d] = 0;
  }
  piVar1 = (int *)(&DAT_10031d34)[param_1 * 0x8d];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    (&DAT_10031d34)[param_1 * 0x8d] = 0;
  }
  if ((undefined *)(&DAT_10031f58)[param_1 * 0x8d] != (undefined *)0x0) {
    FUN_100073e0((undefined *)(&DAT_10031f58)[param_1 * 0x8d]);
    (&DAT_10031f58)[param_1 * 0x8d] = 0;
  }
  if ((undefined *)(&DAT_10031f5c)[param_1 * 0x8d] != (undefined *)0x0) {
    FUN_100073e0((undefined *)(&DAT_10031f5c)[param_1 * 0x8d]);
    (&DAT_10031f5c)[param_1 * 0x8d] = 0;
  }
  (&DAT_10031d44)[param_1 * 0x8d] = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000100f thunk_FUN_10001e70
 * Signature and identifiers may be inferred. Body: 1000100f-10001013
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10001e70(undefined4 param_1,uint param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uStack_8c;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 auStack_64 [14];
  uint uStack_2c;
  uint uStack_14;
  uint uStack_c;
  
  puVar2 = auStack_64;
  for (iVar1 = 0x19; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  auStack_64[0] = 100;
  uStack_8c = 0x10001eae;
  uStack_14 = thunk_FUN_10002070(param_2 >> 0x10 & 0xff,param_2 >> 8 & 0xff,param_2 & 0xff);
  uStack_6c = DAT_10025cc0;
  uStack_74 = 0;
  uStack_70 = 0;
  uStack_68 = param_1;
  uStack_8c = 0;
  (**(code **)(*DAT_100bed40 + 0x14))(DAT_100bed40,&uStack_74);
  uStack_2c = thunk_FUN_10002070(uStack_c >> 0x10 & 0xff,uStack_c >> 8 & 0xff,uStack_c & 0xff);
  uStack_8c = 0;
  (**(code **)(*DAT_100bed40 + 0x14))(DAT_100bed40,&uStack_8c,0,0,0x1000400,&stack0xffffff84);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001014 _QueryInterface@4
 * Signature and identifiers may be inferred. Body: 10001014-10001018
 * Decompiler message: 
 */

undefined * _QueryInterface_4(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
                    /* 0x1014  1  _QueryInterface@4 */
  DAT_100de130 = param_1;
  if (param_1 == (undefined4 *)0x0) {
    return (undefined *)0x0;
  }
  puVar2 = &DAT_100de118;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_1;
    param_1 = param_1 + 1;
    puVar2 = puVar2 + 1;
  }
  DAT_100de130 = &DAT_100de118;
  if (DAT_100de120 == (code *)0x0) {
    DAT_100de120 = thunk_FUN_10004990;
  }
  if (DAT_100de124 == (code *)0x0) {
    DAT_100de124 = thunk_FUN_100049b0;
  }
  if (DAT_100de128 == (code *)0x0) {
    DAT_100de128 = thunk_FUN_100049d0;
  }
  if (DAT_100de12c == (code *)0x0) {
    DAT_100de12c = thunk_FUN_100049f0;
  }
  if (DAT_100de118 != 0x18) {
    (*DAT_100de124)(s_Invalid_structure_size__rimport__1001e414);
  }
  return &DAT_1001e2b0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001019 thunk_FUN_100014e0
 * Signature and identifiers may be inferred. Body: 10001019-1000101d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_100014e0(int param_1)

{
  int iVar1;
  
  DAT_10025cbc = param_1;
  DAT_10025d1c = thunk_FUN_10003390(param_1);
  DAT_10025d20 = 1;
  iVar1 = param_1 * 0x2fc4;
  _DAT_10025e14 = *(undefined4 *)(&DAT_10028dd0 + iVar1);
  DAT_10025d24 = *(undefined4 *)(&DAT_10028db0 + iVar1);
  _DAT_10025ca8 = *(undefined4 *)(&DAT_10025e30 + iVar1);
  _DAT_10025cac = *(undefined4 *)(&DAT_10025e34 + iVar1);
  _DAT_10025cb0 = *(undefined4 *)(&DAT_10025e38 + iVar1);
  DAT_10025e0c = *(undefined4 *)(&DAT_10028dc8 + iVar1);
  _DAT_10025cb4 = *(undefined4 *)(&DAT_10025e3c + iVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000101e thunk_FUN_100033e0
 * Signature and identifiers may be inferred. Body: 1000101e-10001022
 * Decompiler message: 
 */

undefined4 thunk_FUN_100033e0(undefined4 *param_1,undefined4 *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = param_1[4];
  if (((uVar1 == 0) || (param_1[1] != 0x4400)) && (param_1[1] != 0x400)) {
    return 1;
  }
  uVar2 = param_2[4];
  if ((param_2[3] == uVar2) ||
     ((((0xe < param_1[3] - uVar1 && (param_1[3] - uVar1 < param_2[3] - uVar2)) &&
       ((uVar1 != 0 && (uVar1 <= uVar2)))) || ((uVar2 == 0 && (uVar1 != 0)))))) {
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001023 thunk_FUN_10006850
 * Signature and identifiers may be inferred. Body: 10001023-10001027
 * Decompiler message: 
 */

void thunk_FUN_10006850(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_10031d50;
  do {
    if ((piVar1[-3] != 0) && (*piVar1 == 0)) {
      thunk_FUN_100065f0(piVar1[0x82],piVar1[0x83],iVar2);
    }
    piVar1 = piVar1 + 0x8d;
    iVar2 = iVar2 + 1;
  } while ((int)piVar1 < 0x100bed50);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001028 thunk_FUN_10002bb0
 * Signature and identifiers may be inferred. Body: 10001028-1000102c
 * Decompiler message: 
 */

void thunk_FUN_10002bb0(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  DAT_10025cb8 = 0;
  DirectDrawEnumerateA(thunk_FUN_10002ac0,0);
  if (DAT_100de0c0 != 0) {
    iVar1 = DAT_10025cb8 * 0x2fc4;
    puVar3 = &DAT_10025e20;
    puVar4 = &DAT_10025e20 + DAT_10025cb8 * 0xbf1;
    for (iVar2 = 0xbf1; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    wsprintfA(&DAT_10025e40 + iVar1,s__s_DX_Software_1001cda0,&DAT_10025e40 + iVar1);
    iVar1 = DAT_10025cb8 * 0xbf1;
    DAT_10025cb8 = DAT_10025cb8 + 1;
    (&DAT_10028dcc)[iVar1] = 1;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000102d thunk_FUN_100043c0
 * Signature and identifiers may be inferred. Body: 1000102d-10001031
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100043c0(int param_1,undefined4 param_2)

{
  FUN_100043c0(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001032 thunk_FUN_10001b80
 * Signature and identifiers may be inferred. Body: 10001032-10001036
 * Decompiler message: 
 */

void thunk_FUN_10001b80(void)

{
  (**(code **)(*DAT_100bed40 + 0x80))(DAT_100bed40,0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001037 thunk_FUN_10004780
 * Signature and identifiers may be inferred. Body: 10001037-1000103b
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_10004780(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10004780(param_1);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000103c thunk_FUN_10002030
 * Signature and identifiers may be inferred. Body: 1000103c-10001040
 * Decompiler message: 
 */

void __cdecl
thunk_FUN_10002030(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x1f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[1] = param_2;
  *param_1 = 0x7c;
  param_1[0x1a] = param_3;
  param_1[0x1b] = param_4;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001041 thunk_FUN_10005760
 * Signature and identifiers may be inferred. Body: 10001041-10001045
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_10005760(int param_1,uint param_2)

{
  int iVar1;
  
  if ((&DAT_100de144)[param_1] == param_2) {
    return;
  }
  (&DAT_100de144)[param_1] = param_2;
  switch(param_1) {
  case 0:
    iVar1 = 2 - (uint)(param_2 != 0);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x10,iVar1);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x11,iVar1);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 1:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xe,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 2:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x17,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 3:
    DAT_100de178 = DAT_100de178 + 1;
    if ((DAT_100de18c == 0) && (param_2 != 0)) {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,(&DAT_10031d34)[param_2 * 0x8d]);
      if (*(int *)(&DAT_10031d40 + param_2 * 0x234) == 1) {
        thunk_FUN_10005680(1);
        DAT_100de17c = DAT_100de17c + 1;
        return;
      }
    }
    else {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,0);
    }
    thunk_FUN_10005680(0);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 4:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x16,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 5:
    switch(param_2) {
    case 0:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,0);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,1);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,1);
      }
      thunk_FUN_10005760(8,0);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    case 1:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,2);
      break;
    case 2:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,5);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,6);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,1);
      }
      thunk_FUN_10005760(8,1);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    case 3:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,3);
      break;
    default:
      goto switchD_1000578b_caseD_6;
    }
    if (DAT_100de160 != 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,0);
    }
    thunk_FUN_10005760(8,2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 7:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,param_2 != 0 && DAT_100de158 != 1);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 8:
    if (DAT_10025d2c != 0) {
      DAT_100de17c = DAT_100de17c + 1;
      _DAT_100de140 = (float)((float10)param_2 * (float10)1.9073486328125e-06 * (float10)16.0);
      return;
    }
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x2f,param_2);
    _DAT_100de140 = 0.0;
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,8,param_2 >> 1);
    DAT_100de18c = param_2 & 1;
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 0xf:
    if (DAT_10025e10 != 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x34,param_2);
      (**(code **)(*DAT_100bed48 + 0x58))
                (DAT_100bed48,0x38,(-(uint)(param_2 != 0) & 0xfffffffd) + 8);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    }
    break;
  case 0x10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,3,(-(param_2 != 0) & 2U) + 1);
  }
switchD_1000578b_caseD_6:
  DAT_100de17c = DAT_100de17c + 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001046 thunk_FUN_10004ef0
 * Signature and identifiers may be inferred. Body: 10001046-1000104a
 * Decompiler message: 
 */

void thunk_FUN_10004ef0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  iVar2 = (**(code **)(*DAT_100bed48 + 0x28))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_EndScene_error___s_1001e4f0,pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000104b thunk_FUN_100051f0
 * Signature and identifiers may be inferred. Body: 1000104b-1000104f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_100051f0(float param_1,int param_2)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  uint *puVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uStack_14;
  int iStack_10;
  
  if (DAT_100de168 == 0) {
    if (param_2 < 0) {
      param_2 = -param_2;
      uStack_14 = 5;
    }
    else {
      uStack_14 = 6;
    }
    if (0 < param_2) {
      puVar7 = &DAT_100de194;
      iVar10 = (int)&DAT_100de190 - (int)param_1;
      puVar6 = (uint *)((int)param_1 + 0x18);
      iVar8 = (int)&DAT_100de194 - (int)param_1;
      iStack_10 = param_2;
      do {
        puVar7[-1] = puVar6[-6];
        *puVar7 = puVar6[-5];
        fVar2 = (float)puVar6[-3] * 16.0 + _DAT_100de140;
        puVar7[1] = (uint)fVar2;
        puVar7[2] = (uint)fVar2;
        *(uint *)(iVar10 + (int)puVar6) = puVar6[-2];
        *(uint *)(iVar8 + (int)puVar6) = puVar6[-1];
        fVar2 = (float)puVar6[-4];
        if ((DAT_100de160 == 0) || (fVar2 < _DAT_100de994)) {
          iVar9 = 0xff;
        }
        else if (fVar2 <= _DAT_1001e468) {
          DAT_100deeb8 = (int)ROUND((fVar2 - _DAT_100de994) * _DAT_100de990);
          iVar9 = 0xff - DAT_100deeb8;
        }
        else {
          iVar9 = 0;
        }
        uVar3 = *puVar6;
        if (DAT_100de158 == 1) {
          param_1 = (float)(uVar3 >> 0x18) * 0.003921569;
          if (iVar9 < 0x40) {
            param_1 = (float)iVar9 * 0.015625 * param_1;
          }
          _DAT_100deec8 = (uint)ROUND((float)(uVar3 >> 0x10 & 0xff) * param_1 - _DAT_1001e530);
          uVar3 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar6 >> 8 & 0xff) * param_1 - _DAT_1001e530);
          uVar4 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar6 & 0xff) * param_1 - _DAT_1001e530);
          puVar7[3] = ((uVar3 & 0xff | 0xffffff00) << 8 | uVar4 & 0xff) << 8 | _DAT_100deec8 & 0xff;
        }
        else {
          puVar7[3] = uVar3;
          puVar7[4] = iVar9 << 0x18;
        }
        puVar7 = puVar7 + 8;
        puVar6 = puVar6 + 8;
        iStack_10 = iStack_10 + -1;
      } while (iStack_10 != 0);
    }
    DAT_100de170 = DAT_100de170 + -2 + param_2;
    iVar8 = (**(code **)(*DAT_100bed48 + 0x70))
                      (DAT_100bed48,uStack_14,0x1c4,&DAT_100de190,param_2,
                       -(DAT_100de15c != 0) & 4U | 0x18);
    if (iVar8 != 0) {
      puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar5 = thunk_FUN_10003470(iVar8);
      (*(code *)*puVar1)(s__d3d_DrawPrim_Strip_Fan_error____1001e533 + 1,pcVar5);
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001050 thunk_FUN_100016d0
 * Signature and identifiers may be inferred. Body: 10001050-10001054
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_100016d0(int param_1)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int **ppiVar7;
  undefined4 *puVar8;
  int *apiStack_e8 [5];
  int iStack_d4;
  int *piStack_d0;
  int *piStack_cc;
  undefined4 uStack_c8;
  int **ppiStack_c4;
  undefined4 uStack_c0;
  int *piStack_bc;
  undefined1 *puStack_b8;
  undefined4 *puStack_b4;
  undefined4 uStack_b0;
  int *piStack_ac;
  undefined4 uStack_a8;
  undefined4 auStack_6c [2];
  undefined4 uStack_64;
  uint uStack_30;
  
  iVar5 = DAT_10025cbc * 0x2fc4;
  if ((&DAT_10025ec0)[DAT_10025cbc * 0xbf1] == 0) {
    return 0;
  }
  iVar4 = param_1 * 0x50;
  DAT_10025d10 = *(int *)(&DAT_10025f14 + iVar5 + iVar4);
  uStack_a8 = 0x10001726;
  thunk_FUN_100013a0(DAT_10025cbc);
  if (DAT_100bed40 != (int *)0x0) {
    uStack_a8 = 0x10001738;
    (**(code **)(*DAT_100bed40 + 8))();
    DAT_100bed40 = (int *)0x0;
  }
  if (DAT_100bed3c != (int *)0x0) {
    uStack_a8 = 0x1000174d;
    (**(code **)(*DAT_100bed3c + 8))();
    DAT_100bed3c = (int *)0x0;
  }
  if (DAT_100bed44 != (int *)0x0) {
    uStack_a8 = 0x10001762;
    (**(code **)(*DAT_100bed44 + 8))();
    DAT_100bed44 = (int *)0x0;
  }
  if (DAT_10025d10 == 0) {
    uStack_a8 = *(undefined4 *)(DAT_100de130 + 4);
    piStack_ac = DAT_100bed34;
    uStack_b0 = 0x100018e0;
    (**(code **)(*DAT_100bed34 + 0x50))();
    puStack_b8 = *(undefined1 **)(&DAT_10025ed8 + iVar5 + iVar4);
    uStack_b0 = 0;
    puStack_b4 = (undefined4 *)0x0;
    piStack_bc = *(int **)(&DAT_10025ed4 + iVar5 + iVar4);
    uStack_c0 = *(undefined4 *)(&DAT_10025ecc + iVar5 + iVar4);
    ppiStack_c4 = (int **)DAT_100bed34;
    uStack_c8 = 0x10001905;
    iVar5 = (**(code **)(*DAT_100bed34 + 0x54))();
    ppiVar7 = apiStack_e8;
    for (iVar3 = 0x1f; iVar3 != 0; iVar3 = iVar3 + -1) {
      *ppiVar7 = (int *)0x0;
      ppiVar7 = ppiVar7 + 1;
    }
    apiStack_e8[0] = (int *)0x7c;
    apiStack_e8[1] = (int *)0x21;
    DAT_100bed3c = (int *)0x0;
    while( true ) {
      if (DAT_10025d18 == 0) {
        puVar6 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar2 = thunk_FUN_10003470(iVar5);
        (*(code *)*puVar6)(s_Error_creating_flipping_chain_____1001ca6c,pcVar2);
      }
      iStack_d4 = DAT_10025d18;
      iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,apiStack_e8,&DAT_100bed3c,0);
      if (iVar5 == -0x7789fe84) goto LAB_10001a09;
      if (iVar5 == 0) break;
      DAT_10025d18 = DAT_10025d18 + -1;
    }
    auStack_6c[0] = 4;
    (**(code **)(*DAT_100bed3c + 0x30))(DAT_100bed3c,auStack_6c,&DAT_100bed40);
    piVar1 = DAT_100bed3c;
    puVar6 = (undefined4 *)(&DAT_10025ecc + DAT_10025cbc * 0x2fc4 + iVar4);
    puVar8 = &DAT_10025cc0;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    (**(code **)*piVar1)(piVar1,&DAT_100181b0,&DAT_100bed50);
    DAT_100bed54 = 1;
    thunk_FUN_10001d80();
  }
  else {
    DAT_10025cc0 = *(undefined4 *)(&DAT_10025ecc + iVar5 + iVar4);
    DAT_10025cc8 = *(int **)(&DAT_10025ed4 + iVar5 + iVar4);
    uStack_a8 = 0x10001798;
    thunk_FUN_100015a0(1);
    uStack_a8 = *(undefined4 *)(DAT_100de130 + 4);
    piStack_ac = DAT_100bed34;
    uStack_b0 = 0x100017b5;
    (**(code **)(*DAT_100bed34 + 0x50))();
    uStack_b0 = 0;
    puVar6 = (undefined4 *)&stack0xffffff68;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    puStack_b8 = &stack0xffffff68;
    puStack_b4 = &DAT_100bed3c;
    piStack_bc = DAT_100bed34;
    uStack_c0 = 0x100017f5;
    uStack_30 = DAT_10025e0c | 0x200;
    (**(code **)(*DAT_100bed34 + 0x18))();
    ppiStack_c4 = &piStack_ac;
    uStack_c0 = 0;
    uStack_c8 = 0;
    piStack_cc = DAT_100bed34;
    piStack_d0 = (int *)0x10001809;
    (**(code **)(*DAT_100bed34 + 0x10))();
    piStack_d0 = *(int **)(DAT_100de130 + 4);
    iStack_d4 = 0;
    apiStack_e8[4] = piStack_bc;
    apiStack_e8[3] = (int *)0x1000181f;
    (**(code **)(*piStack_bc + 0x20))();
    apiStack_e8[3] = (int *)uStack_c8;
    apiStack_e8[2] = DAT_100bed3c;
    apiStack_e8[1] = (int *)0x1000182f;
    (**(code **)(*DAT_100bed3c + 0x70))();
    if (piStack_d0 != (int *)0x0) {
      apiStack_e8[1] = piStack_d0;
      apiStack_e8[0] = (int *)0x1000183d;
      (**(code **)(*piStack_d0 + 8))();
      piStack_d0 = (int *)0x0;
    }
    ppiStack_c4 = (int **)DAT_10025cc8;
    uStack_c0 = DAT_10025cc0;
    apiStack_e8[1] = (int *)0x0;
    uStack_c8 = 7;
    uStack_64 = 0x2040;
    apiStack_e8[0] = (int *)&DAT_100bed40;
    (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,&piStack_cc);
    piVar1 = DAT_100bed3c;
    DAT_100bed54 = 1;
    puVar6 = (undefined4 *)(&DAT_10025ecc + DAT_10025cbc * 0x2fc4 + iVar4);
    puVar8 = &DAT_10025cc0;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    (**(code **)*piVar1)(piVar1,&DAT_100181b0,&DAT_100bed50);
  }
  iVar5 = thunk_FUN_10004b20();
  if (iVar5 != 0) {
    return 1;
  }
LAB_10001a09:
  thunk_FUN_10001470();
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001055 thunk_FUN_10004ea0
 * Signature and identifiers may be inferred. Body: 10001055-10001059
 * Decompiler message: 
 */

void thunk_FUN_10004ea0(void)

{
  thunk_FUN_10004ea0();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000105a thunk_FUN_10004990
 * Signature and identifiers may be inferred. Body: 1000105a-1000105e
 * Decompiler message: 
 */

void thunk_FUN_10004990(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000105f thunk_FUN_10002e20
 * Signature and identifiers may be inferred. Body: 1000105f-10001063
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10002e20(int param_1)

{
  int iVar1;
  
  *(undefined4 *)(param_1 + 0x2fa4) = 0;
  iVar1 = (**(code **)(*DAT_100bed38 + 0xc))(DAT_100bed38,thunk_FUN_10002c70,param_1);
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_EnumDevices_failed_1001cdb4);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001064 thunk_FUN_100049f0
 * Signature and identifiers may be inferred. Body: 10001064-10001068
 * Decompiler message: 
 */

void thunk_FUN_100049f0(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000106e thunk_FUN_100060b0
 * Signature and identifiers may be inferred. Body: 1000106e-10001072
 * Decompiler message: 
 */

int __cdecl thunk_FUN_100060b0(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  void *pvVar2;
  int iVar3;
  
  iVar3 = 1;
  piVar1 = &DAT_10031f78;
  do {
    if (*piVar1 == 0) {
      if (param_4 != 0) {
        pvVar2 = _malloc(param_1 * param_2);
        *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
        pvVar2 = _malloc(0x400);
        *(void **)(&DAT_10031d3c + iVar3 * 0x234) = pvVar2;
        (&DAT_10031d44)[iVar3 * 0x8d] = 1;
        return iVar3;
      }
      pvVar2 = _malloc(param_1 * param_2 * 4);
      *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
      *(undefined4 *)(&DAT_10031d3c + iVar3 * 0x234) = 0;
      (&DAT_10031d44)[iVar3 * 0x8d] = 1;
      return iVar3;
    }
    piVar1 = piVar1 + 0x8d;
    iVar3 = iVar3 + 1;
  } while (piVar1 < &DAT_100bed44);
  (**(code **)(DAT_100de130 + 0xc))(s_rdx6__Internal_Error__Texture_ta_1001e590);
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001073 thunk_FUN_100048e0
 * Signature and identifiers may be inferred. Body: 10001073-10001077
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100048e0(float param_1,int param_2)

{
  FUN_100048e0(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001078 thunk_FUN_100046a0
 * Signature and identifiers may be inferred. Body: 10001078-1000107c
 * Decompiler message: 
 */

void __cdecl
thunk_FUN_100046a0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,int *param_4,
                  undefined4 *param_5,undefined4 *param_6,int param_7,int param_8)

{
  FUN_100046a0(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000107d thunk_FUN_100043a0
 * Signature and identifiers may be inferred. Body: 1000107d-10001081
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100043a0(int param_1)

{
  FUN_100043a0(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001082 thunk_FUN_10001b10
 * Signature and identifiers may be inferred. Body: 10001082-10001086
 * Decompiler message: 
 */

undefined4 thunk_FUN_10001b10(void)

{
  undefined4 uVar1;
  
  uVar1 = thunk_FUN_10001b10();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001087 thunk_FUN_10002070
 * Signature and identifiers may be inferred. Body: 10001087-1000108b
 * Decompiler message: 
 */

uint __cdecl thunk_FUN_10002070(uint param_1,uint param_2,uint param_3)

{
  return (param_3 >> (8U - (char)DAT_10025ce4 & 0x1f)) << ((byte)DAT_10025cd8 & 0x1f) |
         (param_2 >> (8U - (char)DAT_10025ce0 & 0x1f)) << ((byte)DAT_10025cd4 & 0x1f) |
         (param_1 >> (8U - (char)DAT_10025cdc & 0x1f)) << ((byte)DAT_10025cd0 & 0x1f);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000108c thunk_FUN_100044e0
 * Signature and identifiers may be inferred. Body: 1000108c-10001090
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100044e0(undefined4 param_1)

{
  FUN_100044e0(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001091 thunk_FUN_10005cf0
 * Signature and identifiers may be inferred. Body: 10001091-10001095
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10005cf0(int param_1)

{
  FUN_10005cf0(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001096 thunk_FUN_10001fa0
 * Signature and identifiers may be inferred. Body: 10001096-1000109a
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10001fa0(LPCSTR param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  LPCSTR pCVar4;
  int unaff_retaddr;
  HDC hdc;
  int iStack_4;
  
  hdc = DAT_100bed40;
  iVar2 = (**(code **)(DAT_100bed40->unused + 0x44))(DAT_100bed40,&iStack_4);
  if (iVar2 == 0) {
    SetBkMode(hdc,1);
    SetTextColor(hdc,0xffff);
    uVar3 = 0xffffffff;
    pCVar4 = param_1;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      cVar1 = *pCVar4;
      pCVar4 = pCVar4 + 1;
    } while (cVar1 != '\0');
    TextOutA(hdc,iStack_4,unaff_retaddr,param_1,~uVar3 - 1);
    (**(code **)(DAT_100bed40->unused + 0x68))(DAT_100bed40,hdc);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000109b thunk_FUN_10001470
 * Signature and identifiers may be inferred. Body: 1000109b-1000109f
 * Decompiler message: 
 */

void thunk_FUN_10001470(void)

{
  if (DAT_100bed34 != (int *)0x0) {
    (**(code **)(*DAT_100bed34 + 0x50))(DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),8);
  }
  if (DAT_100bed38 != (int *)0x0) {
    (**(code **)(*DAT_100bed38 + 8))(DAT_100bed38);
    DAT_100bed38 = (int *)0x0;
  }
  if (DAT_100bed30 != (int *)0x0) {
    (**(code **)(*DAT_100bed30 + 8))(DAT_100bed30);
    DAT_100bed30 = (int *)0x0;
  }
  DAT_100bed54 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010a0 thunk_FUN_10001bb0
 * Signature and identifiers may be inferred. Body: 100010a0-100010a4
 * Decompiler message: 
 */

void thunk_FUN_10001bb0(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 auStack_68 [4];
  undefined4 auStack_64 [20];
  undefined4 uStack_14;
  
  if (DAT_100bed54 != 0) {
    puVar3 = auStack_64;
    for (iVar2 = 0x19; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    uStack_14 = 0;
    auStack_64[0] = 100;
    iVar2 = (**(code **)(*DAT_100bed44 + 0x60))(DAT_100bed44);
    if (iVar2 == -0x7789fe3e) {
      (**(code **)(*DAT_100bed44 + 0x6c))(DAT_100bed44);
    }
    if ((300 < DAT_10025cc0) &&
       (iVar2 = (**(code **)(*DAT_100bed44 + 0x14))
                          (DAT_100bed44,&stack0xffffff88,0,0,0x3000000,auStack_68), iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_ZBuffer_Clear_failed___s__1001cad0,pcVar1);
    }
    if (DAT_10025d10 == 0) {
      iVar2 = (**(code **)(*DAT_100bed3c + 0x60))(DAT_100bed3c);
      if (iVar2 == -0x7789fe3e) {
        (**(code **)(*DAT_100bed3c + 0x6c))(DAT_100bed3c);
      }
      iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      while (iVar2 == -0x7789fde4) {
        iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      }
    }
    else if ((300 < DAT_10025ca0 - DAT_10025c98) &&
            (iVar2 = (**(code **)(*DAT_100bed3c + 0x14))
                               (DAT_100bed3c,&DAT_10025c88,DAT_100bed40,&DAT_10025c98,0x1000000,0),
            iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_Windowed_Mode_Blit_failed___s__1001caa8,pcVar1);
      return;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010a5 thunk_FUN_10001b10
 * Signature and identifiers may be inferred. Body: 100010a5-100010a9
 * Decompiler message: 
 */

undefined4 thunk_FUN_10001b10(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10001b10();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010aa thunk_FUN_10004910
 * Signature and identifiers may be inferred. Body: 100010aa-100010ae
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_10004910(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10004910(param_1);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010af thunk_FUN_100069b0
 * Signature and identifiers may be inferred. Body: 100010af-100010b3
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100069b0(uint *param_1,uint *param_2,int param_3,int param_4,int param_5)

{
  int *piVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  uint uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  int extraout_EDX;
  int iVar10;
  uint *puVar11;
  int iVar12;
  uint *puStack_10;
  uint uStack_c;
  uint uStack_8;
  
  puVar6 = param_2;
  iVar12 = 0;
  iVar4 = *(int *)(param_4 + 0x10);
  iVar5 = *(int *)(param_4 + 0x20);
  uStack_8 = 0;
  if (*(int *)(param_4 + 0x1c) != 0) {
    do {
      uStack_c = 0;
      if (*(int *)(param_4 + 0x18) != 0) {
        piVar1 = &DAT_10025d40 + iVar4 * 8;
        puVar11 = param_1;
        param_2 = param_1;
        puStack_10 = param_1;
        do {
          iVar10 = *piVar1;
          if ((iVar10 == 8) && (param_3 != 0)) {
            iVar10 = 0;
            *(undefined1 *)param_2 = *(undefined1 *)(iVar12 + (int)puVar6);
            param_2 = (uint *)((int)param_2 + 1);
            iVar12 = iVar12 + 1;
          }
          if (*piVar1 == 0x10) {
            uVar8 = (undefined2)((uint)iVar4 >> 0x10);
            if ((param_3 != 0) && (iVar10 = iVar5, iVar5 == 0)) {
              uVar7 = (uint)*(byte *)(iVar12 + (int)puVar6);
              uVar7 = thunk_FUN_10007070((uint)*(byte *)(param_3 + uVar7 * 4 + 2),
                                         CONCAT22(uVar8,(ushort)*(byte *)(param_3 + 1 + uVar7 * 4)),
                                         (uint)*(byte *)(param_3 + uVar7 * 4),0,iVar4);
              *(short *)puVar11 = (short)uVar7;
              puVar11 = (uint *)((int)puVar11 + 2);
              iVar12 = iVar12 + 1;
              iVar10 = extraout_EDX;
            }
            if (*piVar1 == 0x10) {
              if ((param_3 != 0) && (iVar10 = iVar5, iVar5 != 0)) {
                pbVar2 = (byte *)(iVar12 + (int)puVar6);
                iVar12 = iVar12 + 1;
                iVar10 = 0;
                *(undefined2 *)puVar11 = *(undefined2 *)(param_4 + 0x28 + (uint)*pbVar2 * 2);
                puVar11 = (uint *)((int)puVar11 + 2);
              }
              if ((*piVar1 == 0x10) && (param_3 == 0)) {
                uVar9 = (undefined2)((uint)piVar1 >> 0x10);
                uVar7 = thunk_FUN_10007070(CONCAT22(uVar9,(ushort)*(byte *)(iVar12 + 2 + (int)puVar6
                                                                           )),
                                           CONCAT22(uVar8,(ushort)*(byte *)(iVar12 + 1 + (int)puVar6
                                                                           )),
                                           CONCAT22((short)((uint)iVar10 >> 0x10),
                                                    (ushort)*(byte *)(iVar12 + (int)puVar6)),
                                           CONCAT22(uVar9,(ushort)*(byte *)(iVar12 + 3 + (int)puVar6
                                                                           )),iVar4);
                *(short *)puVar11 = (short)uVar7;
                puVar11 = (uint *)((int)puVar11 + 2);
                iVar12 = iVar12 + 4;
              }
            }
          }
          if ((*piVar1 == 0x20) && (param_3 != 0)) {
            pbVar2 = (byte *)(iVar12 + (int)puVar6);
            puVar3 = (undefined1 *)(param_3 + (uint)*pbVar2 * 4);
            iVar12 = iVar12 + 1;
            *puStack_10 = (uint)CONCAT21(CONCAT11(*(undefined1 *)(param_3 + 2 + (uint)*pbVar2 * 4),
                                                  puVar3[1]),*puVar3);
            puStack_10 = puStack_10 + 1;
          }
          uStack_c = uStack_c + 1;
        } while (uStack_c < *(uint *)(param_4 + 0x18));
      }
      uStack_8 = uStack_8 + 1;
      param_1 = (uint *)((int)param_1 + param_5);
    } while (uStack_8 < *(uint *)(param_4 + 0x1c));
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010b4 thunk_FUN_100015a0
 * Signature and identifiers may be inferred. Body: 100010b4-100010b8
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100015a0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (DAT_10025d10 != 0) {
    GetWindowRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10022cb0);
    GetClientRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10025c98);
    GetClientRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10025c88);
    ClientToScreen(*(HWND *)(DAT_100de130 + 4),(LPPOINT)&DAT_10025c88);
    ClientToScreen(*(HWND *)(DAT_100de130 + 4),(LPPOINT)&DAT_10025c90);
    iVar1 = GetSystemMetrics(0x20);
    iVar1 = DAT_10025cc0 + iVar1 * 2;
    iVar2 = GetSystemMetrics(0x21);
    iVar3 = GetSystemMetrics(4);
    iVar2 = DAT_10025cc8 + iVar3 + iVar2 * 2;
    iVar3 = DAT_10022cb4;
    iVar4 = DAT_10022cb0;
    if (param_1 != 0) {
      iVar4 = GetSystemMetrics(0);
      iVar3 = GetSystemMetrics(1);
      iVar3 = (iVar3 - iVar2) / 2;
      iVar4 = (iVar4 - iVar1) / 2;
    }
    SetWindowPos(*(HWND *)(DAT_100de130 + 4),(HWND)0xfffffffe,iVar4,iVar3,iVar1,iVar2,0x40);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010be thunk_FUN_10003020
 * Signature and identifiers may be inferred. Body: 100010be-100010c2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_10003020(int param_1)

{
  uint uVar1;
  uint auStack_18 [6];
  
  auStack_18[0] = 1;
  auStack_18[1] = 2;
  auStack_18[2] = 4;
  auStack_18[3] = 0x10;
  auStack_18[4] = 0x18;
  auStack_18[5] = 0x20;
  uVar1 = 0;
  do {
    if ((*(uint *)(param_1 + 0xa4) & *(uint *)((int)auStack_18 + uVar1)) != 0) {
      *(undefined4 *)(param_1 + 0x2f94) = *(undefined4 *)((int)auStack_18 + uVar1 + 0xc);
      _DAT_100de0b0 = *(undefined4 *)(param_1 + 0x10);
      _DAT_100de0b4 = *(undefined4 *)(param_1 + 0x14);
      _DAT_100de0b8 = *(undefined4 *)(param_1 + 0x18);
      _DAT_100de0bc = *(undefined4 *)(param_1 + 0x1c);
      (**(code **)(*DAT_100bed30 + 0x20))(DAT_100bed30,0,0,param_1,thunk_FUN_10002e70);
    }
    uVar1 = uVar1 + 4;
  } while (uVar1 < 0xc);
  if (*(int *)(param_1 + 0xa0) == 0) {
    *(undefined4 *)(param_1 + 0x2fa4) = 0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010c3 thunk_FUN_100068a0
 * Signature and identifiers may be inferred. Body: 100010c3-100010c7
 * Decompiler message: 
 */

void thunk_FUN_100068a0(void)

{
  FUN_100068a0();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010c8 thunk_FUN_10004750
 * Signature and identifiers may be inferred. Body: 100010c8-100010cc
 * Decompiler message: 
 */

undefined * __cdecl thunk_FUN_10004750(int param_1)

{
  undefined *puVar1;
  
  puVar1 = FUN_10004750(param_1);
  return puVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010cd thunk_FUN_10004b20
 * Signature and identifiers may be inferred. Body: 100010cd-100010d1
 * Decompiler message: 
 */

undefined4 thunk_FUN_10004b20(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piStack_b4;
  int iStack_a0;
  int aiStack_9c [4];
  int aiStack_8c [18];
  undefined4 auStack_44 [8];
  uint uStack_24;
  
  piStack_b4 = aiStack_9c;
  puVar3 = &DAT_100de144;
  for (iVar2 = 0x12; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0xffffffff;
    puVar3 = puVar3 + 1;
  }
  puVar3 = &DAT_10031d30;
  for (iVar2 = 0x23400; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  piVar4 = aiStack_9c;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  DAT_100de178 = 0;
  DAT_100de17c = 0;
  DAT_100de170 = 0;
  DAT_100de174 = 0;
  DAT_100de15c = 0;
  (**(code **)(*DAT_100bed38 + 0x28))(DAT_100bed38,&DAT_10025ca8,thunk_FUN_100033e0);
  if (iStack_a0 == 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_rdx6__No_DepthBuffer__1001e4b4);
  }
  DAT_10025e10 = (uint)(aiStack_9c[0] != 0);
  DAT_10025d1c = iStack_a0 - aiStack_9c[0];
  piVar4 = aiStack_8c;
  for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  aiStack_8c[0] = 0x7c;
  aiStack_8c[1] = 0x1007;
  uStack_24 = DAT_10025e0c | 0x20000;
  puVar3 = (undefined4 *)&stack0xffffff54;
  puVar5 = auStack_44;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  aiStack_8c[3] = DAT_10025cc0;
  aiStack_8c[2] = DAT_10025cc8;
  thunk_FUN_10002150(&PTR_caseD_8876081c_10004000,&stack0xffffff50,&piStack_b4);
  if (*(int *)(&DAT_10028dc0 + DAT_10025cbc * 0x2fc4) != 0) {
    piStack_b4 = (int *)((int)piStack_b4 - *(int *)(&DAT_10028dbc + DAT_10025cbc * 0x2fc4));
  }
  if (piStack_b4 < (int *)(DAT_10025cc8 * DAT_10025cc0 * 2)) {
    return 0;
  }
  iVar2 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,aiStack_8c,&DAT_100bed44,0);
  if (iVar2 == -0x7789fe84) {
    return 0;
  }
  if (iVar2 < 0) {
    puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar1 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar3)(s_ZBuffer_Creation_error___s_1001e494,pcVar1);
  }
  (**(code **)(*DAT_100bed40 + 0xc))(DAT_100bed40,DAT_100bed44);
  iVar2 = (**(code **)(*DAT_100bed38 + 0x20))
                    (DAT_100bed38,&DAT_10025ca8,DAT_100bed40,&DAT_100bed48,0);
  if (iVar2 < 0) {
    puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar1 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar3)(s_Create3DDevice_Error___s_1001e474,pcVar1);
  }
  thunk_FUN_10005d50();
  thunk_FUN_10003190();
  thunk_FUN_10004dc0();
  thunk_FUN_100054f0();
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010d2 thunk_FUN_10001b80
 * Signature and identifiers may be inferred. Body: 100010d2-100010d6
 * Decompiler message: 
 */

void thunk_FUN_10001b80(void)

{
  thunk_FUN_10001b80();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010d7 thunk_FUN_10004ea0
 * Signature and identifiers may be inferred. Body: 100010d7-100010db
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10004ea0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  _DAT_10022cac = 0;
  _DAT_10022ca8 = 0;
  iVar2 = (**(code **)(*DAT_100bed48 + 0x24))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_BeginScene_error___s_1001e4d0,pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010dc thunk_FUN_10004dc0
 * Signature and identifiers may be inferred. Body: 100010dc-100010e0
 * Decompiler message: 
 */

void thunk_FUN_10004dc0(void)

{
  int iVar1;
  int **ppiVar2;
  int *piStack_44;
  int *apiStack_40 [4];
  
  apiStack_40[3] = (int *)0x0;
  apiStack_40[2] = (int *)&DAT_100bed4c;
  apiStack_40[1] = DAT_100bed38;
  apiStack_40[0] = (int *)0x10004dd6;
  (**(code **)(*DAT_100bed38 + 0x18))();
  apiStack_40[0] = DAT_100bed4c;
  piStack_44 = DAT_100bed48;
  ppiVar2 = &piStack_44;
  (**(code **)(*DAT_100bed48 + 0x14))();
  for (iVar1 = 0xb; ppiVar2 = ppiVar2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *ppiVar2 = (int *)0x0;
  }
  apiStack_40[1] = (int *)0x0;
  apiStack_40[2] = (int *)0x0;
  apiStack_40[3] = (int *)DAT_10025cc0;
  apiStack_40[0] = (int *)0x2c;
  (**(code **)(*DAT_100bed4c + 0x44))(DAT_100bed4c,apiStack_40);
  (**(code **)(*DAT_100bed48 + 0x30))(DAT_100bed48,DAT_100bed4c);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010e1 thunk_FUN_100047b0
 * Signature and identifiers may be inferred. Body: 100010e1-100010e5
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100047b0(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  FUN_100047b0(param_1,param_2,param_3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010e6 thunk_FUN_10003260
 * Signature and identifiers may be inferred. Body: 100010e6-100010ea
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_10003260(undefined4 param_1)

{
  switch(param_1) {
  case 1:
    return 0x4000;
  case 2:
    return 0x2000;
  default:
    return 0;
  case 4:
    return 0x1000;
  case 8:
    return 0x800;
  case 0x10:
    return 0x400;
  case 0x18:
    return 0x200;
  case 0x20:
    return 0x100;
  }
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010eb thunk_FUN_100044b0
 * Signature and identifiers may be inferred. Body: 100010eb-100010ef
 * Decompiler message: 
 */

void thunk_FUN_100044b0(void)

{
  thunk_FUN_10006280();
  thunk_FUN_10001470();
  DAT_10025d20 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010f0 thunk_FUN_10004940
 * Signature and identifiers may be inferred. Body: 100010f0-100010f4
 * Decompiler message: 
 */

void thunk_FUN_10004940(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *(undefined4 *)(&DAT_10028ddc + DAT_10025cbc * 0x2fc4);
  *param_2 = *(undefined4 *)(&DAT_10028de0 + DAT_10025cbc * 0x2fc4);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010f5 thunk_FUN_10003470
 * Signature and identifiers may be inferred. Body: 100010f5-100010f9
 * Decompiler message: 
 */

char * __cdecl thunk_FUN_10003470(int param_1)

{
  if (param_1 < -0x7789fdb4) {
    if (param_1 == -0x7789fdb5) {
      return s_DDERR_WRONGMODE_1001d940;
    }
    if (param_1 < -0x7789fe81) {
      if (param_1 == -0x7789fe82) {
        return s_DDERR_OVERLAYCANTCLIP_1001de24;
      }
      if (param_1 < -0x7789ff2b) {
        if (param_1 == -0x7789ff2c) {
          return s_DDERR_NOCOOPERATIVELEVELSET_1001e048;
        }
        if (param_1 < -0x7789ffa0) {
          if (param_1 == -0x7789ffa1) {
            return s_DDERR_INCOMPATIBLEPRIMARY_1001e174;
          }
          if (param_1 < -0x7789fffa) {
            if (param_1 == -0x7789fffb) {
              return s_DDERR_ALREADYINITIALIZED_1001e21c;
            }
            if (param_1 < -0x7ffbfe0f) {
              if (param_1 == -0x7ffbfe10) {
                return s_DDERR_NOTINITIALIZED_1001e26c;
              }
              if (param_1 == -0x7fffbfff) {
                return s_DDERR_UNSUPPORTED_1001e288;
              }
              if (param_1 == -0x7fffbffb) {
                return s_DDERR_GENERIC_1001e2a0;
              }
            }
            else {
              if (param_1 == -0x7ff8fff2) {
                return s_DDERR_OUTOFMEMORY_1001e23c;
              }
              if (param_1 == -0x7ff8ffa9) {
                return s_DDERR_INVALIDPARAMS_1001e254;
              }
            }
          }
          else {
            switch(param_1) {
            case -0x7789fff6:
              return s_DDERR_CANNOTATTACHSURFACE_1001e1fc;
            case -0x7789ffec:
              return s_DDERR_CANNOTDETACHSURFACE_1001e1dc;
            case -0x7789ffd8:
              return s_DDERR_CURRENTLYNOTAVAIL_1001e1c0;
            case -0x7789ffc9:
              return s_DDERR_EXCEPTION_1001e1ac;
            case -0x7789ffa6:
              return s_DDERR_HEIGHTALIGN_1001e194;
            }
          }
        }
        else {
          switch(param_1) {
          case -0x7789ff9c:
            return s_DDERR_INVALIDCAPS_1001e15c;
          case -0x7789ff92:
            return s_DDERR_INVALIDCLIPLIST_1001e140;
          case -0x7789ff88:
            return s_DDERR_INVALIDMODE_1001e128;
          case -0x7789ff7e:
            return s_DDERR_INVALIDOBJECT_1001e110;
          case -0x7789ff6f:
            return s_DDERR_INVALIDPIXELFORMAT_1001e0f0;
          case -0x7789ff6a:
            return s_DDERR_INVALIDRECT_1001e0d8;
          case -0x7789ff60:
            return s_DDERR_LOCKEDSURFACES_1001e0bc;
          case -0x7789ff56:
            return s_DDERR_NO3D_1001e0ac;
          case -0x7789ff4c:
            return s_DDERR_NOALPHAHW_1001e098;
          case -0x7789ff33:
            return s_DDERR_NOCLIPLIST_1001e084;
          case -0x7789ff2e:
            return s_DDERR_NOCOLORCONVHW_1001e06c;
          }
        }
      }
      else {
        switch(param_1) {
        case -0x7789ff29:
          return s_DDERR_NOCOLORKEY_1001e034;
        case -0x7789ff24:
          return s_DDERR_NOCOLORKEYHW_1001e01c;
        case -0x7789ff22:
          return s_DDERR_NODIRECTDRAWSUPPORT_1001dffc;
        case -0x7789ff1f:
          return s_DDERR_NOEXCLUSIVEMODE_1001dfe0;
        case -0x7789ff1a:
          return s_DDERR_NOFLIPHW_1001dfcc;
        case -0x7789ff10:
          return s_DDERR_NOGDI_1001dfbc;
        case -0x7789ff06:
          return s_DDERR_NOMIRRORHW_1001dfa8;
        case -0x7789ff01:
          return s_DDERR_NOTFOUND_1001df94;
        case -0x7789fefc:
          return s_DDERR_NOOVERLAYHW_1001df7c;
        case -0x7789fef2:
          return s_DDERR_OVERLAPPINGRECTS_1001df60;
        case -0x7789fee8:
          return s_DDERR_NORASTEROPHW_1001df48;
        case -0x7789fede:
          return s_DDERR_NOROTATIONHW_1001df30;
        case -0x7789feca:
          return s_DDERR_NOSTRETCHHW_1001df18;
        case -0x7789fec4:
          return s_DDERR_NOT4BITCOLOR_1001df00;
        case -0x7789fec3:
          return s_DDERR_NOT4BITCOLORINDEX_1001dee4;
        case -0x7789fec0:
          return s_DDERR_NOT8BITCOLOR_1001decc;
        case -0x7789feb6:
          return s_DDERR_NOTEXTUREHW_1001deb4;
        case -0x7789feb1:
          return s_DDERR_NOVSYNCHW_1001dea0;
        case -0x7789feac:
          return s_DDERR_NOZBUFFERHW_1001de88;
        case -0x7789fea2:
          return s_DDERR_NOZOVERLAYHW_1001de70;
        case -0x7789fe98:
          return s_DDERR_OUTOFCAPS_1001de5c;
        case -0x7789fe84:
          return s_DDERR_OUTOFVIDEOMEMORY_1001de40;
        }
      }
    }
    else {
      switch(param_1) {
      case -0x7789fe80:
        return s_DDERR_OVERLAYCOLORKEYONLYONEACTI_1001ddf8;
      case -0x7789fe7d:
        return s_DDERR_PALETTEBUSY_1001dde0;
      case -0x7789fe70:
        return s_DDERR_COLORKEYNOTSET_1001ddc4;
      case -0x7789fe66:
        return s_DDERR_SURFACEALREADYATTACHED_1001dda0;
      case -0x7789fe5c:
        return s_DDERR_SURFACEALREADYDEPENDENT_1001dd7c;
      case -0x7789fe52:
        return s_DDERR_SURFACEBUSY_1001dd64;
      case -0x7789fe4d:
        return s_DDERR_CANTLOCKSURFACE_1001dd48;
      case -0x7789fe48:
        return s_DDERR_SURFACEISOBSCURED_1001dd2c;
      case -0x7789fe3e:
        return s_DDERR_SURFACELOST_1001dd14;
      case -0x7789fe34:
        return s_DDERR_SURFACENOTATTACHED_1001dcf4;
      case -0x7789fe2a:
        return s_DDERR_TOOBIGHEIGHT_1001dcdc;
      case -0x7789fe20:
        return s_DDERR_TOOBIGSIZE_1001dcc8;
      case -0x7789fe16:
        return s_DDERR_TOOBIGWIDTH_1001dcb0;
      case -0x7789fe02:
        return s_DDERR_UNSUPPORTEDFORMAT_1001dc94;
      case -0x7789fdf8:
        return s_DDERR_UNSUPPORTEDMASK_1001dc78;
      case -0x7789fdf7:
        return s_DDERR_INVALIDSTREAM_1001dc60;
      case -0x7789fde7:
        return s_DDERR_VERTICALBLANKINPROGRESS_1001dc3c;
      case -0x7789fde4:
        return s_DDERR_WASSTILLDRAWING_1001dc20;
      case -0x7789fdd0:
        return s_DDERR_XALIGN_1001dc10;
      case -0x7789fdcf:
        return s_DDERR_INVALIDDIRECTDRAWGUID_1001dbec;
      case -0x7789fdce:
        return s_DDERR_DIRECTDRAWALREADYCREATED_1001dbc4;
      case -0x7789fdcd:
        return s_DDERR_NODIRECTDRAWHW_1001dba8;
      case -0x7789fdcc:
        return s_DDERR_PRIMARYSURFACEALREADYEXIST_1001db80;
      case -0x7789fdcb:
        return s_DDERR_NOEMULATION_1001db68;
      case -0x7789fdca:
        return s_DDERR_REGIONTOOSMALL_1001db4c;
      case -0x7789fdc9:
        return s_DDERR_CLIPPERISUSINGHWND_1001db2c;
      case -0x7789fdc8:
        return s_DDERR_NOCLIPPERATTACHED_1001db10;
      case -0x7789fdc7:
        return s_DDERR_NOHWND_1001db00;
      case -0x7789fdc6:
        return s_DDERR_HWNDSUBCLASSED_1001dae4;
      case -0x7789fdc5:
        return s_DDERR_HWNDALREADYSET_1001dac8;
      case -0x7789fdc4:
        return s_DDERR_NOPALETTEATTACHED_1001daac;
      case -0x7789fdc3:
        return s_DDERR_NOPALETTEHW_1001da94;
      case -0x7789fdc2:
        return s_DDERR_BLTFASTCANTCLIP_1001da78;
      case -0x7789fdc1:
        return s_DDERR_NOBLTHW_1001da68;
      case -0x7789fdc0:
        return s_DDERR_NODDROPSHW_1001da54;
      case -0x7789fdbf:
        return s_DDERR_OVERLAYNOTVISIBLE_1001da38;
      case -0x7789fdbe:
        return s_DDERR_NOOVERLAYDEST_1001da20;
      case -0x7789fdbd:
        return s_DDERR_INVALIDPOSITION_1001da04;
      case -0x7789fdbc:
        return s_DDERR_NOTAOVERLAYSURFACE_1001d9e4;
      case -0x7789fdbb:
        return s_DDERR_EXCLUSIVEMODEALREADYSET_1001d9c0;
      case -0x7789fdba:
        return s_DDERR_NOTFLIPPABLE_1001d9a8;
      case -0x7789fdb9:
        return s_DDERR_CANTDUPLICATE_1001d990;
      case -0x7789fdb8:
        return s_DDERR_NOTLOCKED_1001d97c;
      case -0x7789fdb7:
        return s_DDERR_CANTCREATEDC_1001d964;
      case -0x7789fdb6:
        return s_DDERR_NODC_1001d954;
      }
    }
  }
  else if (param_1 < -0x7789fd93) {
    if (param_1 == -0x7789fd94) {
      return s_DDERR_DCALREADYCREATED_1001d85c;
    }
    switch(param_1) {
    case -0x7789fdb4:
      return s_DDERR_IMPLICITLYCREATED_1001d924;
    case -0x7789fdb3:
      return s_DDERR_NOTPALETTIZED_1001d90c;
    case -0x7789fdb2:
      return s_DDERR_UNSUPPORTEDMODE_1001d8f0;
    case -0x7789fdb1:
      return s_DDERR_NOMIPMAPHW_1001d8dc;
    case -0x7789fdb0:
      return s_DDERR_INVALIDSURFACETYPE_1001d8bc;
    case -0x7789fda8:
      return s_DDERR_NOOPTIMIZEHW_1001d8a4;
    case -0x7789fda7:
      return s_DDERR_NOTLOADED_1001d890;
    case -0x7789fda6:
      return s_DDERR_NOFOCUSWINDOW_1001d878;
    }
  }
  else if (param_1 < -0x7789fd1b) {
    if (param_1 == -0x7789fd1c) {
      return s_D3DERR_MATERIAL_CREATE_FAILED_1001d338;
    }
    switch(param_1) {
    case -0x7789fd8a:
      return s_DDERR_NONONLOCALVIDMEM_1001d840;
    case -0x7789fd80:
      return s_DDERR_CANTPAGELOCK_1001d828;
    case -0x7789fd6c:
      return s_DDERR_CANTPAGEUNLOCK_1001d80c;
    case -0x7789fd58:
      return s_DDERR_NOTPAGELOCKED_1001d7f4;
    case -0x7789fd4e:
      return s_DDERR_MOREDATA_1001d7e0;
    case -0x7789fd4d:
      return s_DDERR_EXPIRED_1001d7d0;
    case -0x7789fd49:
      return s_DDERR_VIDEONOTACTIVE_1001d7b4;
    case -0x7789fd45:
      return s_DDERR_DEVICEDOESNTOWNSURFACE_1001d790;
    case -0x7789fd44:
      return s_D3DERR_BADMAJORVERSION_1001d774;
    case -0x7789fd43:
      return s_D3DERR_BADMINORVERSION_1001d758;
    case -0x7789fd3f:
      return s_D3DERR_INVALID_DEVICE_1001d73c;
    case -0x7789fd3e:
      return s_D3DERR_INITFAILED_1001d724;
    case -0x7789fd3d:
      return s_D3DERR_DEVICEAGGREGATED_1001d708;
    case -0x7789fd3a:
      return s_D3DERR_EXECUTE_CREATE_FAILED_1001d6e4;
    case -0x7789fd39:
      return s_D3DERR_EXECUTE_DESTROY_FAILED_1001d6c0;
    case -0x7789fd38:
      return s_D3DERR_EXECUTE_LOCK_FAILED_1001d6a0;
    case -0x7789fd37:
      return s_D3DERR_EXECUTE_UNLOCK_FAILED_1001d67c;
    case -0x7789fd36:
      return s_D3DERR_EXECUTE_LOCKED_1001d660;
    case -0x7789fd35:
      return s_D3DERR_EXECUTE_NOT_LOCKED_1001d640;
    case -0x7789fd34:
      return s_D3DERR_EXECUTE_FAILED_1001d624;
    case -0x7789fd33:
      return s_D3DERR_EXECUTE_CLIPPED_FAILED_1001d600;
    case -0x7789fd30:
      return s_D3DERR_TEXTURE_NO_SUPPORT_1001d5e0;
    case -0x7789fd2f:
      return s_D3DERR_TEXTURE_CREATE_FAILED_1001d5bc;
    case -0x7789fd2e:
      return s_D3DERR_TEXTURE_DESTROY_FAILED_1001d598;
    case -0x7789fd2d:
      return s_D3DERR_TEXTURE_LOCK_FAILED_1001d578;
    case -0x7789fd2c:
      return s_D3DERR_TEXTURE_UNLOCK_FAILED_1001d554;
    case -0x7789fd2b:
      return s_D3DERR_TEXTURE_LOAD_FAILED_1001d534;
    case -0x7789fd2a:
      return s_D3DERR_TEXTURE_SWAP_FAILED_1001d514;
    case -0x7789fd29:
      return s_D3DERR_TEXTURE_LOCKED_1001d4f8;
    case -0x7789fd28:
      return s_D3DERR_TEXTURE_NOT_LOCKED_1001d4d8;
    case -0x7789fd27:
      return s_D3DERR_TEXTURE_GETSURF_FAILED_1001d4b4;
    case -0x7789fd26:
      return s_D3DERR_MATRIX_CREATE_FAILED_1001d490;
    case -0x7789fd25:
      return s_D3DERR_MATRIX_DESTROY_FAILED_1001d46c;
    case -0x7789fd24:
      return s_D3DERR_MATRIX_SETDATA_FAILED_1001d448;
    case -0x7789fd23:
      return s_D3DERR_MATRIX_GETDATA_FAILED_1001d424;
    case -0x7789fd22:
      return s_D3DERR_SETVIEWPORTDATA_FAILED_1001d400;
    case -0x7789fd21:
      return s_D3DERR_INVALIDCURRENTVIEWPORT_1001d3dc;
    case -0x7789fd20:
      return s_D3DERR_INVALIDPRIMITIVETYPE_1001d3b8;
    case -0x7789fd1f:
      return s_D3DERR_INVALIDVERTEXTYPE_1001d398;
    case -0x7789fd1e:
      return s_D3DERR_TEXTURE_BADSIZE_1001d37c;
    case -0x7789fd1d:
      return s_D3DERR_INVALIDRAMPTEXTURE_1001d35c;
    }
  }
  else if (param_1 < -0x7789f7ff) {
    if (param_1 == -0x7789f800) {
      return s_D3DERR_INVALIDVERTEXFORMAT_1001d09c;
    }
    switch(param_1) {
    case -0x7789fd1b:
      return s_D3DERR_MATERIAL_DESTROY_FAILED_1001d310;
    case -0x7789fd1a:
      return s_D3DERR_MATERIAL_SETDATA_FAILED_1001d2e8;
    case -0x7789fd19:
      return s_D3DERR_MATERIAL_GETDATA_FAILED_1001d2c0;
    case -0x7789fd18:
      return s_D3DERR_INVALIDPALETTE_1001d2a4;
    case -0x7789fd17:
      return s_D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY_1001d27c;
    case -0x7789fd16:
      return s_D3DERR_ZBUFF_NEEDS_VIDEOMEMORY_1001d254;
    case -0x7789fd15:
      return s_D3DERR_SURFACENOTINVIDMEM_1001d234;
    case -0x7789fd12:
      return s_D3DERR_LIGHT_SET_FAILED_1001d218;
    case -0x7789fd11:
      return s_D3DERR_LIGHTHASVIEWPORT_1001d1fc;
    case -0x7789fd10:
      return s_D3DERR_LIGHTNOTINTHISVIEWPORT_1001d1d8;
    case -0x7789fd08:
      return s_D3DERR_SCENE_IN_SCENE_1001d1bc;
    case -0x7789fd07:
      return s_D3DERR_SCENE_NOT_IN_SCENE_1001d19c;
    case -0x7789fd06:
      return s_D3DERR_SCENE_BEGIN_FAILED_1001d17c;
    case -0x7789fd05:
      return s_D3DERR_SCENE_END_FAILED_1001d160;
    case -0x7789fcfe:
      return s_D3DERR_INBEGIN_1001d14c;
    case -0x7789fcfd:
      return s_D3DERR_NOTINBEGIN_1001d134;
    case -0x7789fcfc:
      return s_D3DERR_NOVIEWPORTS_1001d11c;
    case -0x7789fcfb:
      return s_D3DERR_VIEWPORTDATANOTSET_1001d0fc;
    case -0x7789fcfa:
      return s_D3DERR_VIEWPORTHASNODEVICE_1001d0dc;
    case -0x7789fcf9:
      return s_D3DERR_NOCURRENTVIEWPORT_1001d0bc;
    }
  }
  else {
    switch(param_1) {
    case -0x7789f7fe:
      return s_D3DERR_COLORKEYATTACHED_1001d080;
    case -0x7789f7f4:
      return s_D3DERR_VERTEXBUFFEROPTIMIZED_1001d05c;
    case -0x7789f7f3:
      return s_D3DERR_VBUF_CREATE_FAILED_1001d03c;
    case -0x7789f7f2:
      return s_D3DERR_VERTEXBUFFERLOCKED_1001d01c;
    case -0x7789f7ea:
      return s_D3DERR_ZBUFFER_NOTPRESENT_1001cffc;
    case -0x7789f7e9:
      return s_D3DERR_STENCILBUFFER_NOTPRESENT_1001cfd4;
    case -0x7789f7e8:
      return s_D3DERR_WRONGTEXTUREFORMAT_1001cfb4;
    case -0x7789f7e7:
      return s_D3DERR_UNSUPPORTEDCOLOROPERATION_1001cf8c;
    case -0x7789f7e6:
      return s_D3DERR_UNSUPPORTEDCOLORARG_1001cf6c;
    case -0x7789f7e5:
      return s_D3DERR_UNSUPPORTEDALPHAOPERATION_1001cf44;
    case -0x7789f7e4:
      return s_D3DERR_UNSUPPORTEDALPHAARG_1001cf24;
    case -0x7789f7e3:
      return s_D3DERR_TOOMANYOPERATIONS_1001cf04;
    case -0x7789f7e2:
      return s_D3DERR_CONFLICTINGTEXTUREFILTER_1001cedc;
    case -0x7789f7e1:
      return s_D3DERR_UNSUPPORTEDFACTORVALUE_1001ceb8;
    case -0x7789f7df:
      return s_D3DERR_CONFLICTINGRENDERSTATE_1001ce94;
    case -0x7789f7de:
      return s_D3DERR_UNSUPPORTEDTEXTUREFILTER_1001ce6c;
    case -0x7789f7dd:
      return s_D3DERR_TOOMANYPRIMITIVES_1001ce4c;
    case -0x7789f7dc:
      return s_D3DERR_INVALIDMATRIX_1001ce30;
    case -0x7789f7db:
      return s_D3DERR_TOOMANYVERTICES_1001ce14;
    case -0x7789f7da:
      return s_D3DERR_CONFLICTINGTEXTUREPALETTE_1001cdec;
    }
  }
  FUN_10007203(&DAT_100de0c8,(byte *)s_Unknown_error__Code_0x_08X_1001cdcc);
  return &DAT_100de0c8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010fa thunk_FUN_100064b0
 * Signature and identifiers may be inferred. Body: 100010fa-100010fe
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100064b0(int param_1,undefined4 param_2)

{
  FUN_100064b0(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010ff thunk_FUN_10003190
 * Signature and identifiers may be inferred. Body: 100010ff-10001103
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10003190(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 auStack_1f8 [24];
  uint uStack_198;
  undefined4 uStack_15c;
  undefined4 auStack_fc [63];
  
  puVar2 = auStack_fc;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = auStack_1f8;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  auStack_fc[0] = 0xfc;
  auStack_1f8[0] = 0xfc;
  (**(code **)(*DAT_100bed48 + 0xc))(DAT_100bed48,auStack_1f8,auStack_fc);
  _DAT_10025d30 = uStack_15c;
  DAT_10025d2c = ~uStack_198 >> 0xe & 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001104 thunk_FUN_100021a0
 * Signature and identifiers may be inferred. Body: 10001104-10001108
 * Decompiler message: 
 */

void thunk_FUN_100021a0(void)

{
  int iVar1;
  undefined4 *puVar2;
  char *pcVar3;
  undefined4 *puStack_5d0;
  undefined4 uStack_5cc;
  uint uStack_5a8;
  undefined4 auStack_5a4 [92];
  undefined1 auStack_434 [1020];
  int iStack_38;
  int iStack_34;
  int iStack_8;
  
  puVar2 = auStack_5a4;
  for (iVar1 = 0x5f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puStack_5d0 = auStack_5a4;
  auStack_5a4[0] = 0x17c;
  uStack_5cc = 0;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x2c))(DAT_100bed34);
  if (iVar1 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_get_caps__enum_cpp__1001cd7c);
  }
  if ((uStack_5a8 & 0x80000) == 0) {
    *(undefined4 *)(iStack_8 + 0x2f8c) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2f8c) = 1;
  }
  if ((uStack_5a8 & 0x20000) == 0) {
    *(undefined4 *)(iStack_8 + 0x2f90) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2f90) = 1;
  }
  *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x6c))(DAT_100bed34,auStack_434,0);
  if (iVar1 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_get_device_identifier__1001cd58);
  }
  (**(code **)(DAT_100de130 + 8))(s_D3D__dwVendorId_0x_08X__dwDevice_1001cd24,iStack_38,iStack_34);
  uStack_5cc = 0;
  puStack_5d0 = (undefined4 *)0x0;
  thunk_FUN_10002150(&PTR_caseD_8876081c_10004000,&puStack_5d0,&uStack_5cc);
  puVar2 = puStack_5d0;
  *(undefined4 *)(iStack_8 + 0x2f98) = uStack_5cc;
  uStack_5cc = 0;
  puStack_5d0 = (undefined4 *)0x0;
  thunk_FUN_10002150(&LAB_10001000,&puStack_5d0,&uStack_5cc);
  *(undefined4 *)(iStack_8 + 0x2f9c) = uStack_5cc;
  *(undefined4 *)(iStack_8 + 0x2fb4) = 0;
  *(undefined4 *)(iStack_8 + 0x2fb8) = 0x1000;
  if (ABS((float10)(uint)((int)puVar2 - (int)puStack_5d0)) <= (float10)((uint)puVar2 >> 2)) {
    *(undefined4 *)(iStack_8 + 0x2fa0) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2fa0) = 1;
    *(int *)(iStack_8 + 0x2f98) = *(int *)(iStack_8 + 0x2f98) - (int)puStack_5d0;
  }
  *(int *)(iStack_8 + 0x2fc0) = iStack_34;
  *(int *)(iStack_8 + 0x2fbc) = iStack_38;
  if (iStack_38 == 0x5333) {
    if (iStack_34 == 0x8a22) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__S3_SAVAGE_4_1001cd0c);
      *(undefined4 *)(iStack_8 + 0x2fb8) = 0x500;
      return;
    }
  }
  else if (iStack_38 == 0x1002) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_video_card_1001ccf0);
    if ((((iStack_34 == 0x4742) || (iStack_34 == 0x4744)) || (iStack_34 == 0x4749)) ||
       (iStack_34 == 0x4750)) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_Rage_Pro_1001ccc0);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 1;
      *(undefined4 *)(iStack_8 + 0x2fb4) = 1;
      return;
    }
    if (iStack_34 == 0x5246) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_Rage_128_1001ccd8);
      return;
    }
  }
  else if (iStack_38 == 0x121a) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_video_card_1001cca4);
    if (iStack_34 == 1) {
      pcVar3 = s_D3D__3dfx_Voodoo_1001cc8c;
LAB_10002422:
      (**(code **)(DAT_100de130 + 8))(pcVar3);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 1;
      *(undefined4 *)(iStack_8 + 0x2fb4) = 1;
      return;
    }
    if (iStack_34 == 2) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo2_1001cc74);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
      return;
    }
    if (iStack_34 == 3) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo_Banshee_1001cc54);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
      return;
    }
    if (iStack_34 == 5) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo3_1001cc3c);
      *(undefined4 *)(iStack_8 + 0x2fb8) = 0x500;
      return;
    }
  }
  else if (iStack_38 == 0x8086) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__Intel_video_card_1001cc20);
    if (iStack_34 == 0x7800) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__Intel_i740_1001cc0c);
      return;
    }
  }
  else {
    if (iStack_38 == 0x10de) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__NVidia_video_card_1001cbf0);
      if ((iStack_34 == 0x18) || (iStack_34 == 0x19)) {
        pcVar3 = s_D3D__Riva_128_1001cb5c;
        goto LAB_10002422;
      }
      if (iStack_34 == 0x20) {
        pcVar3 = s_D3D__Riva_TNT_1001cbdc;
      }
      else {
        if (iStack_34 == 0x28) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Riva_TNT2_1001cbc8);
          return;
        }
        if (iStack_34 == 0x29) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Riva_TNT2_Ultra_1001cbac);
          return;
        }
        if ((iStack_34 == 0x100) || (iStack_34 == 0x101)) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__NVidia_GeForce256_1001cb70);
          return;
        }
        if (iStack_34 != 0x150) {
          return;
        }
        pcVar3 = s_D3D__NVidia_GeForce2_GTS_1001cb8c;
      }
    }
    else {
      if (iStack_38 == 0x102b) {
        (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_video_card_1001cb40);
        if (iStack_34 == 0x521) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_G200_1001cb28);
          return;
        }
        if (iStack_34 != 0x525) {
          return;
        }
        (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_G400_1001cb10);
        return;
      }
      pcVar3 = s_D3D__Direct3D_accelerator_1001caf0;
    }
    (**(code **)(DAT_100de130 + 8))(pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001109 thunk_FUN_100064e0
 * Signature and identifiers may be inferred. Body: 10001109-1000110d
 * Decompiler message: 
 */

int __cdecl
thunk_FUN_100064e0(int param_1,int param_2,undefined4 *param_3,undefined4 *param_4,
                  undefined4 param_5,int param_6)

{
  int iVar1;
  
  iVar1 = FUN_100064e0(param_1,param_2,param_3,param_4,param_5,param_6);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000110e thunk_FUN_10005d30
 * Signature and identifiers may be inferred. Body: 1000110e-10001112
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_10005d30(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10005d30(param_1);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001113 thunk_FUN_10004430
 * Signature and identifiers may be inferred. Body: 10001113-10001117
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_10004430(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10004430(param_1);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001118 thunk_FUN_10003100
 * Signature and identifiers may be inferred. Body: 10001118-1000111c
 * Decompiler message: 
 */

undefined4 thunk_FUN_10003100(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  thunk_FUN_10002bb0();
  if (DAT_10025cb8 != 0) {
    uVar2 = 0;
    if (DAT_10025cb8 != 0) {
      puVar1 = &DAT_10025e20;
      do {
        thunk_FUN_10001470();
        thunk_FUN_100013a0(uVar2);
        thunk_FUN_100021a0();
        thunk_FUN_10002e20((int)puVar1);
        puVar1[0x28] = 0;
        thunk_FUN_10003020((int)puVar1);
        thunk_FUN_10002780((int)puVar1);
        uVar2 = uVar2 + 1;
        puVar1 = puVar1 + 0xbf1;
      } while (uVar2 < DAT_10025cb8);
    }
    return 1;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001122 thunk_FUN_100049b0
 * Signature and identifiers may be inferred. Body: 10001122-10001126
 * Decompiler message: 
 */

void thunk_FUN_100049b0(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001127 thunk_FUN_10002ac0
 * Signature and identifiers may be inferred. Body: 10001127-1000112b
 * Decompiler message: 
 */

undefined4 thunk_FUN_10002ac0(undefined4 *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_10025cb8;
  if (DAT_10025cb8 < 3) {
    if (param_1 == (undefined4 *)0x0) {
      iVar2 = DAT_10025cb8 * 0x2fc4;
      (&DAT_10025e20)[DAT_10025cb8 * 0xbf1] = 0;
      (&DAT_10025e24)[uVar1 * 0xbf1] = 0;
      *(undefined4 *)(&DAT_10025e28 + iVar2) = 0;
      *(undefined4 *)(&DAT_10025e2c + iVar2) = 0;
    }
    else {
      iVar2 = DAT_10025cb8 * 0x2fc4;
      (&DAT_10025e20)[DAT_10025cb8 * 0xbf1] = *param_1;
      (&DAT_10025e24)[uVar1 * 0xbf1] = param_1[1];
      *(undefined4 *)(&DAT_10025e28 + iVar2) = param_1[2];
      *(undefined4 *)(&DAT_10025e2c + iVar2) = param_1[3];
    }
    wsprintfA(&DAT_10025e40 + uVar1 * 0x2fc4,&DAT_1001cd9c,param_2);
    iVar2 = DAT_10025cb8 * 0xbf1;
    DAT_10025cb8 = DAT_10025cb8 + 1;
    (&DAT_10028dcc)[iVar2] = 0;
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000112c thunk_FUN_10004f30
 * Signature and identifiers may be inferred. Body: 1000112c-10001130
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10004f30(int param_1,int param_2)

{
  FUN_10004f30(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001131 thunk_FUN_10004680
 * Signature and identifiers may be inferred. Body: 10001131-10001135
 * Decompiler message: 
 */

void thunk_FUN_10004680(void)

{
  FUN_10004680();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001136 thunk_FUN_10005d50
 * Signature and identifiers may be inferred. Body: 10001136-1000113a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10005d50(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  uint *puVar8;
  int aiStack_64 [24];
  int iStack_4;
  
  aiStack_64[10] = 1;
  aiStack_64[0xb] = 1;
  aiStack_64[0xc] = 2;
  aiStack_64[0xd] = 2;
  aiStack_64[7] = 0;
  aiStack_64[8] = 0;
  aiStack_64[9] = 0;
  aiStack_64[0] = 0x20;
  aiStack_64[1] = 0x10;
  aiStack_64[2] = 8;
  aiStack_64[3] = 0x20;
  aiStack_64[4] = 0x10;
  aiStack_64[5] = 0x20;
  aiStack_64[6] = 0x10;
  uVar3 = 0;
  do {
    iVar2 = *(int *)((int)aiStack_64 + uVar3 + 0x1c);
    piVar5 = aiStack_64 + 0xe;
    for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
      *piVar5 = 0;
      piVar5 = piVar5 + 1;
    }
    aiStack_64[0xf] = *(undefined4 *)((int)aiStack_64 + uVar3);
    iStack_4 = 0;
    aiStack_64[0xe] = iVar2;
    (**(code **)(*DAT_100bed48 + 0x20))
              (DAT_100bed48,explicit_callback_body_10005f50,aiStack_64 + 0xe);
    if (iStack_4 != 0) {
      piVar5 = aiStack_64 + 0x10;
      piVar6 = &DAT_10025d34 + iVar2 * 8;
      for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
        *piVar6 = *piVar5;
        piVar5 = piVar5 + 1;
        piVar6 = piVar6 + 1;
      }
      (&DAT_10025d94)[iVar2] = 1;
      (&DAT_10025d38)[iVar2 * 8] = (&DAT_10025d38)[iVar2 * 8] & 0xfff18163;
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0x1c);
  if ((DAT_10025d94 == 0) || (DAT_10025d9c == 0)) {
    (**(code **)(DAT_100de130 + 0xc))(s_Couldn_t_find_all_needed_texture_1001e55c);
  }
  if (DAT_10025d98 == 0) {
    _DAT_10025d28 = 1;
    DAT_10025d98 = 1;
    puVar4 = &DAT_10025d34;
    puVar7 = &DAT_10025d54;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar7 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar7 = puVar7 + 1;
    }
  }
  puVar8 = &DAT_10025d44;
  piVar5 = (int *)&DAT_10025db4;
  do {
    piVar5[-5] = puVar8[-1];
    thunk_FUN_10003320(*puVar8,piVar5 + -4,piVar5);
    thunk_FUN_10003320(puVar8[1],piVar5 + -3,piVar5 + 1);
    thunk_FUN_10003320(puVar8[2],piVar5 + -2,piVar5 + 2);
    thunk_FUN_10003320(puVar8[3],piVar5 + -1,piVar5 + 3);
    piVar5 = piVar5 + 9;
    puVar8 = puVar8 + 8;
  } while (piVar5 < &DAT_10025e20);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000113b thunk_FUN_100020f0
 * Signature and identifiers may be inferred. Body: 1000113b-1000113f
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100020f0(undefined4 param_1)

{
  FUN_100020f0(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001140 thunk_FUN_10002c70
 * Signature and identifiers may be inferred. Body: 10001140-10001144
 * Decompiler message: 
 */

undefined4
thunk_FUN_10002c70(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5
                  ,int param_6)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10002c70(param_1,param_2,param_3,param_4,param_5,param_6);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001145 thunk_FUN_10005cb0
 * Signature and identifiers may be inferred. Body: 10001145-10001149
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10005cb0(float param_1,float param_2)

{
  FUN_10005cb0(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000114a thunk_FUN_10004ef0
 * Signature and identifiers may be inferred. Body: 1000114a-1000114e
 * Decompiler message: 
 */

void thunk_FUN_10004ef0(void)

{
  thunk_FUN_10004ef0();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000114f thunk_FUN_10004570
 * Signature and identifiers may be inferred. Body: 1000114f-10001153
 * Decompiler message: 
 */

undefined4 thunk_FUN_10004570(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10004570();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001154 thunk_FUN_10006be0
 * Signature and identifiers may be inferred. Body: 10001154-10001158
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10006be0(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char *pcVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  int extraout_ECX;
  int iVar6;
  int unaff_ESI;
  byte *pbVar7;
  int *unaff_EDI;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int *piVar10;
  int *piStack_4bc;
  char *pcStack_4b8;
  undefined4 uVar11;
  undefined4 auStack_47c [2];
  undefined4 uStack_474;
  undefined4 uStack_470;
  undefined4 auStack_464 [12];
  undefined4 auStack_434 [9];
  undefined4 uStack_410;
  undefined4 uStack_404;
  uint *puStack_2c;
  int iStack_28;
  int iStack_8;
  
  thunk_FUN_10002030(auStack_47c,0x101007,0x1000,0x14);
  uStack_474 = param_3[7];
  puVar9 = &DAT_10025d34 + param_3[4] * 8;
  puVar8 = auStack_434;
  for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar8 = *puVar9;
    puVar9 = puVar9 + 1;
    puVar8 = puVar8 + 1;
  }
  uStack_470 = param_3[6];
  uStack_404 = 0;
  iVar5 = (**(code **)(*DAT_100bed34 + 0x18))();
  if (iVar5 != 0) {
    puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
    pcStack_4b8 = (char *)0x10006c65;
    pcStack_4b8 = thunk_FUN_10003470(iVar5);
    piStack_4bc = (int *)s_Surface_creation_error___s_1001e880;
    (*(code *)*puVar9)();
  }
  if ((&DAT_10025d40)[param_3[4] * 8] == 8) {
    puVar9 = &uStack_410;
    for (iVar5 = 0x100; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar9 = 0;
      puVar9 = puVar9 + 1;
    }
    puVar9 = &uStack_410;
    iVar5 = 0x100;
    puVar1 = (undefined1 *)(iStack_8 + 1);
    do {
      *(undefined1 *)puVar9 = puVar1[1];
      (puVar1 + 4)[(int)auStack_434 + (0x20 - iStack_8)] = *puVar1;
      puVar1[(int)&uStack_410 + (1 - iStack_8)] = puVar1[-1];
      puVar9 = puVar9 + 1;
      iVar5 = iVar5 + -1;
      puVar1 = puVar1 + 4;
    } while (iVar5 != 0);
    pcStack_4b8 = &stack0xfffffb60;
    uVar11 = 0;
    piStack_4bc = &uStack_410;
    (**(code **)(*DAT_100bed34 + 0x14))(DAT_100bed34,0x4c);
    (**(code **)(*(int *)*param_3 + 0x7c))((int *)*param_3,uVar11);
    if (unaff_EDI != (int *)0x0) {
      pcStack_4b8 = (char *)0x10006d0e;
      (**(code **)(*unaff_EDI + 8))();
    }
  }
  piStack_4bc = (int *)*param_3;
  pcStack_4b8 = &DAT_100184a0;
  iVar5 = (**(code **)*piStack_4bc)();
  if (iVar5 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_obtain_texture_pointer_1001e85c);
  }
  if (*(int *)(&DAT_10028dd4 + DAT_10025cbc * 0x2fc4) != 0) {
    unaff_ESI = 0;
    if ((&DAT_10025d40)[param_3[4] * 8] != 8) {
      unaff_ESI = 0xffffff;
    }
    iVar5 = (**(code **)(*(int *)*param_3 + 0x74))((int *)*param_3,8,&stack0xfffffb60);
    if (iVar5 != 0) {
      (**(code **)(DAT_100de130 + 0xc))(s_Cant_set_color_key_1001e840);
    }
  }
  thunk_FUN_10002030((undefined4 *)&stack0xfffffb68,0,0,0);
  uVar11 = 1;
  piVar10 = (int *)0x0;
  iVar5 = (**(code **)(*(int *)*param_3 + 100))((int *)*param_3,0,&stack0xfffffb68,1,0);
  uVar3 = 0;
  if (iVar5 != 0) {
    pcStack_4b8 = (undefined *)0x1;
    thunk_FUN_10002030((undefined4 *)&stack0xfffffb54,0x1007,0x1800,0);
    puVar9 = &DAT_10025d34 + param_3[4] * 8;
    puVar8 = auStack_464;
    for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar9;
      puVar9 = puVar9 + 1;
      puVar8 = puVar8 + 1;
    }
    iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,&stack0xfffffb54,&piStack_4bc,0);
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar9)(s_Create_surface_error___s_1001e820,pcVar2);
    }
    thunk_FUN_10002030(&piStack_4bc,0,0,0);
    iVar5 = (**(code **)(*piVar10 + 100))(piVar10,0,&piStack_4bc,1,0);
    uVar3 = 0;
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar5);
      uVar3 = (*(code *)*puVar9)(s_Could_not_lock_temp_surface___08_1001e7f4,iVar5,pcVar2);
    }
  }
  if (((param_3[8] != 0) && (iVar5 = param_3[4] * 0x20, (&DAT_10025d40)[param_3[4] * 8] != 0)) &&
     (iStack_28 != 0)) {
    puVar9 = param_3 + 10;
    pbVar7 = (byte *)(iStack_28 + 2);
    iVar6 = 0x100;
    do {
      uVar3 = thunk_FUN_10007070(CONCAT22((short)((uint)param_3[4] >> 0x10),(ushort)*pbVar7),
                                 CONCAT22((short)((uint)iVar5 >> 0x10),(ushort)pbVar7[-1]),
                                 CONCAT22((short)(uVar3 >> 0x10),(ushort)pbVar7[-2]),0,param_3[4]);
      *(short *)puVar9 = (short)uVar3;
      puVar9 = (undefined4 *)((int)puVar9 + 2);
      pbVar7 = pbVar7 + 4;
      iVar6 = iVar6 + -1;
      iVar5 = extraout_ECX;
    } while (iVar6 != 0);
  }
  thunk_FUN_100069b0((uint *)0x0,puStack_2c,iStack_28,(int)param_3,unaff_ESI);
  pcVar2 = pcStack_4b8;
  if (pcStack_4b8 == (undefined *)0x0) {
    (**(code **)(*(int *)*param_3 + 0x80))((int *)*param_3,0);
  }
  else {
    (**(code **)(*piStack_4bc + 0x80))(piStack_4bc,0);
    piVar10 = (int *)0x0;
    iVar5 = (**(code **)(*(int *)*param_3 + 0x14))((int *)*param_3,0,uVar11,0,0x1000000);
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar4 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar9)(s_Blit___s_1001e7e4,pcVar4);
    }
    if (piVar10 != (int *)0x0) {
      (**(code **)(*piVar10 + 8))(piVar10);
    }
  }
  param_3[9] = (uint)(pcVar2 == (undefined *)0x0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001159 thunk_FUN_10001bb0
 * Signature and identifiers may be inferred. Body: 10001159-1000115d
 * Decompiler message: 
 */

void thunk_FUN_10001bb0(void)

{
  thunk_FUN_10001bb0();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000115e thunk_FUN_10002150
 * Signature and identifiers may be inferred. Body: 1000115e-10001162
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10002150(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_10 = param_1;
  uStack_c = 0;
  uStack_8 = 0;
  uStack_4 = 0;
  (**(code **)(*DAT_100bed34 + 0x5c))(DAT_100bed34,&uStack_10,param_2,param_3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001163 thunk_FUN_10003320
 * Signature and identifiers may be inferred. Body: 10001163-10001167
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10003320(uint param_1,int *param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if (param_1 == 0) {
    *param_2 = 0;
    *param_3 = 0;
    return;
  }
  uVar2 = 1;
  iVar3 = 0;
  iVar4 = 0;
  uVar1 = param_1 & 1;
  while (uVar1 == 0) {
    uVar2 = uVar2 << 1;
    iVar4 = iVar4 + 1;
    uVar1 = param_1 & uVar2;
  }
  for (; (param_1 & uVar2) != 0; uVar2 = uVar2 << 1) {
    iVar3 = iVar3 + 1;
  }
  *param_2 = iVar4;
  *param_3 = iVar3;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001168 thunk_FUN_10001d80
 * Signature and identifiers may be inferred. Body: 10001168-1000116c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10001d80(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  float10 fVar4;
  float10 extraout_ST0;
  float10 fVar5;
  longlong lVar6;
  int iStack_604;
  undefined2 uStack_600;
  undefined2 auStack_5fe [255];
  undefined2 uStack_400;
  undefined2 auStack_3fe [255];
  undefined2 uStack_200;
  undefined2 auStack_1fe [255];
  
  fVar4 = (float10)1.0 / (float10)_DAT_10025d14;
  uStack_600 = 0;
  uStack_400 = 0;
  uStack_200 = 0;
  iStack_604 = 1;
  puVar2 = auStack_3fe;
  iVar3 = 0xff;
  do {
    fVar5 = (float10)log2((float10)iStack_604 * (float10)0.00390625);
    fVar5 = (float10)1.4426950408889634 * (float10)0.6931471805599453 * fVar5 * fVar4;
    fVar4 = ROUND(fVar5);
    fVar5 = (float10)f2xm1(fVar5 - fVar4);
    fscale((float10)1 + fVar5,fVar4);
    lVar6 = __ftol();
    uVar1 = (undefined2)lVar6;
    puVar2[-0x100] = uVar1;
    *puVar2 = uVar1;
    puVar2[0x100] = uVar1;
    iStack_604 = iStack_604 + 1;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + -1;
    fVar4 = extraout_ST0;
  } while (iVar3 != 0);
  (**(code **)(*DAT_100bed50 + 0x10))(DAT_100bed50,0,&uStack_600);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000116d thunk_FUN_100054f0
 * Signature and identifiers may be inferred. Body: 1000116d-10001171
 * Decompiler message: 
 */

void thunk_FUN_100054f0(void)

{
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,6,0);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,4,4);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,5,2);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x10,2);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x11,2);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1a,1);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1d,0);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,7,1);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,0);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x10,0);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x18,8);
  if (DAT_10025e10 != 0) {
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x39,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x3a,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x38,5);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x35,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x36,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x37,3);
  }
  (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,0);
  DAT_100de168 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001172 thunk_FUN_10005680
 * Signature and identifiers may be inferred. Body: 10001172-10001176
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10005680(undefined4 param_1)

{
  int iVar1;
  
  if (*(int *)(&DAT_10028dd4 + DAT_10025cbc * 0x2fc4) != 0) {
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x29,param_1);
    return;
  }
  iVar1 = 8;
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x18,8);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x19,(-(uint)(iVar1 != 0) & 0xfffffffc) + 8);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xf,iVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001177 thunk_FUN_10004850
 * Signature and identifiers may be inferred. Body: 10001177-1000117b
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10004850(LPCSTR param_1,undefined4 param_2,byte *param_3)

{
  FUN_10004850(param_1,param_2,param_3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000117c thunk_FUN_10004730
 * Signature and identifiers may be inferred. Body: 1000117c-10001180
 * Decompiler message: 
 */

undefined4 thunk_FUN_10004730(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10004730();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001181 thunk_FUN_100049d0
 * Signature and identifiers may be inferred. Body: 10001181-10001185
 * Decompiler message: 
 */

void thunk_FUN_100049d0(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001186 thunk_FUN_10004820
 * Signature and identifiers may be inferred. Body: 10001186-1000118a
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10004820(undefined4 param_1,uint param_2)

{
  FUN_10004820(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000118b thunk_FUN_100065f0
 * Signature and identifiers may be inferred. Body: 1000118b-1000118f
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100065f0(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int iStack_80;
  int aiStack_7c [2];
  undefined4 uStack_74;
  undefined4 uStack_70;
  uint *puStack_6c;
  undefined4 auStack_34 [9];
  uint *puStack_10;
  int iStack_c;
  
  iVar3 = param_3 * 0x234;
  if (*(int *)(&DAT_10031d54 + iVar3) == 0) {
    thunk_FUN_10002030(aiStack_7c,0x1007,0x1800,0);
    uStack_70 = (&DAT_10031d48)[param_3 * 0x8d];
    puVar4 = &DAT_10025d34 + *(int *)(&DAT_10031d40 + iVar3) * 8;
    puVar5 = auStack_34;
    for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_74 = (&DAT_10031d4c)[param_3 * 0x8d];
    piVar7 = &iStack_80;
    piVar8 = (int *)0x0;
    iVar1 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,aiStack_7c);
    if (iVar1 != 0) {
      puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar1);
      (*(code *)*puVar4)(s_Temp_surface_for_proc_text_error_1001e6b0,pcVar2);
    }
    thunk_FUN_10002030((undefined4 *)&stack0xffffff74,0,0,0);
    piVar6 = (int *)0x0;
    iVar1 = (**(code **)(*piVar8 + 100))(piVar8,0,&stack0xffffff74,1);
    if (iVar1 != 0) {
      (**(code **)(DAT_100de130 + 0xc))(s_Could_not_lock_temp_surface_for_p_1001e67c);
    }
  }
  else {
    thunk_FUN_10002030(aiStack_7c,0,0,0);
    piVar6 = (int *)(&DAT_10031d30)[param_3 * 0x8d];
    piVar7 = aiStack_7c;
    iVar1 = (**(code **)(*piVar6 + 100))(piVar6,0,piVar7,1);
    if (iVar1 != 0) {
      puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar1);
      (*(code *)*puVar4)(s_During_direct_proc_text_updating_1001e6e0,pcVar2);
    }
  }
  puVar4 = &DAT_10031d30 + param_3 * 0x8d;
  thunk_FUN_100069b0(puStack_6c,puStack_10,iStack_c,(int)puVar4,iStack_80);
  if (*(int *)(&DAT_10031d54 + iVar3) != 0) {
    (**(code **)(*(int *)*puVar4 + 0x80))((int *)*puVar4,0);
    return;
  }
  (**(code **)(*piVar7 + 0x80))(piVar7,0);
  iVar3 = (**(code **)(*(int *)*puVar4 + 0x14))((int *)*puVar4,0,piVar6,0,0x1000000,0);
  if (iVar3 != 0) {
    puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar2 = thunk_FUN_10003470(iVar3);
    (*(code *)*puVar4)(s_Blit_Error___s_1001e668,pcVar2);
  }
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 8))(piVar6);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001190 thunk_FUN_10006280
 * Signature and identifiers may be inferred. Body: 10001190-10001194
 * Decompiler message: 
 */

void thunk_FUN_10006280(void)

{
  int iVar1;
  uint unaff_EBX;
  int iVar2;
  uint unaff_EBP;
  uint unaff_ESI;
  int *piVar3;
  uint unaff_EDI;
  uint uVar4;
  int *piStack_30;
  undefined4 *puStack_2c;
  undefined4 *puStack_28;
  undefined4 *puStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  int iStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  puStack_24 = &uStack_1c;
  iStack_c = 0;
  puStack_28 = &uStack_14;
  uStack_8 = 0;
  uStack_4 = 0;
  puStack_2c = &uStack_10;
  uStack_10 = 0x1000;
  piStack_30 = DAT_100bed34;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x5c))();
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_GetAvailableVidMem_failed_1001e60c);
  }
  iVar1 = iStack_c;
  uVar4 = 0;
  iVar2 = 0;
  piVar3 = &DAT_10031f60;
  do {
    if ((piVar3[-0x87] != 0) && ((*piVar3 == 0 || (iVar1 != 0)))) {
      if (piVar3[-2] != 0) {
        if (piVar3[-1] == 0) {
          uVar4 = uVar4 + piVar3[-0x86] * piVar3[-0x85] * 4;
        }
        else {
          uVar4 = uVar4 + 0x400 + piVar3[-0x86] * piVar3[-0x85];
        }
      }
      thunk_FUN_100061a0(iVar2);
    }
    piVar3 = piVar3 + 0x8d;
    iVar2 = iVar2 + 1;
  } while (piVar3 < &DAT_100bef60);
  uStack_1c = 0;
  uStack_18 = 0;
  uStack_14 = 0;
  uStack_20 = 0x1000;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x5c))(DAT_100bed34,&uStack_20,&puStack_28,&piStack_30);
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_GetAvailableVidMem_failed_1001e60c);
  }
  (**(code **)(DAT_100de130 + 8))
            (s_rdx6___dk__dk__>__dk__dk___dk_us_1001e5c8,unaff_ESI >> 10,unaff_EBX >> 10,
             unaff_EDI >> 10,unaff_EBP >> 10,unaff_EDI - unaff_ESI >> 10,uVar4 >> 10);
  (**(code **)(*DAT_100bed38 + 0x2c))(DAT_100bed38);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001195 thunk_FUN_10004610
 * Signature and identifiers may be inferred. Body: 10001195-10001199
 * Decompiler message: 
 */

void __cdecl
thunk_FUN_10004610(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
                  undefined4 *param_5,undefined4 *param_6)

{
  FUN_10004610(param_1,param_2,param_3,param_4,param_5,param_6);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000119a thunk_FUN_10007070
 * Signature and identifiers may be inferred. Body: 1000119a-1000119e
 * Decompiler message: 
 */

uint __cdecl
thunk_FUN_10007070(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                  int param_5)

{
  int iVar1;
  
  if (param_5 == 1) {
    if ((((ushort)param_1 == 0) && ((ushort)param_2 == 0)) && ((ushort)param_3 == 0)) {
      param_4 = 0xff;
    }
    else {
      param_4 = 0;
    }
  }
  iVar1 = param_5 * 0x24;
  return CONCAT22((short)((uint)param_4 >> 0x10),
                  (ushort)param_4 >>
                  (8U - (char)*(undefined4 *)(&DAT_10025dc0 + param_5 * 0x24) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025db0 + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_3 >> 0x10),
                  (ushort)param_3 >> (8U - (char)*(undefined4 *)(&DAT_10025dbc + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025dac + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_2 >> 0x10),
                  (ushort)param_2 >> (8U - (char)*(undefined4 *)(&DAT_10025db8 + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025da8 + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_1 >> 0x10),
                  (ushort)param_1 >> (8U - (char)*(undefined4 *)(&DAT_10025db4 + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025da4 + iVar1) & 0x1f);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000119f thunk_FUN_10004590
 * Signature and identifiers may be inferred. Body: 1000119f-100011a3
 * Decompiler message: 
 */

undefined4 thunk_FUN_10004590(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10004590();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011a4 thunk_FUN_100045b0
 * Signature and identifiers may be inferred. Body: 100011a4-100011a8
 * Decompiler message: 
 */

undefined4 thunk_FUN_100045b0(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_100045b0();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011a9 thunk_FUN_10003390
 * Signature and identifiers may be inferred. Body: 100011a9-100011ad
 * Decompiler message: 
 */

int __cdecl thunk_FUN_10003390(int param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(&DAT_10025ec8 + param_1 * 0x2fc4);
  if ((uVar1 & 1) != 0) {
    return 0x10;
  }
  if ((uVar1 & 2) != 0) {
    return 0x18;
  }
  return (uVar1 & 4) << 3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011ae thunk_FUN_100013a0
 * Signature and identifiers may be inferred. Body: 100011ae-100011b2
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100013a0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  thunk_FUN_10001470();
  iVar2 = DirectDrawCreate(&DAT_10025e20 + param_1 * 0xbf1,&DAT_100bed30,0);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(pcVar3);
  }
  iVar2 = (**(code **)*DAT_100bed30)(DAT_100bed30,&DAT_100180d0,&DAT_100bed34);
  if (iVar2 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Invalid_DirectX_version__Must_be_1001ca30);
  }
  (**(code **)(*DAT_100bed34 + 0x50))(DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),8);
  (**(code **)*DAT_100bed30)(DAT_100bed30,&DAT_100183f0,&DAT_100bed38);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011b3 thunk_FUN_10006440
 * Signature and identifiers may be inferred. Body: 100011b3-100011b7
 * Decompiler message: 
 */

undefined4 * __cdecl thunk_FUN_10006440(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  if (param_1 == (undefined4 *)0x0) {
    return (undefined4 *)0x0;
  }
  puVar1 = _malloc(param_2);
  if (puVar1 == (undefined4 *)0x0) {
    (**(code **)(DAT_100de130 + 0xc))(s_CreateLocalCopy____Failed_to_all_1001e62c,param_2);
  }
  puVar3 = puVar1;
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)puVar3 = *(undefined1 *)param_1;
    param_1 = (undefined4 *)((int)param_1 + 1);
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  return puVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011b8 thunk_FUN_100045f0
 * Signature and identifiers may be inferred. Body: 100011b8-100011bc
 * Decompiler message: 
 */

undefined4 thunk_FUN_100045f0(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_100045f0();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011bd thunk_FUN_10002780
 * Signature and identifiers may be inferred. Body: 100011bd-100011c1
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10002780(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint unaff_EBX;
  uint *puVar6;
  uint unaff_ESI;
  uint *puVar7;
  uint unaff_EDI;
  uint *puVar8;
  uint auStack_d4 [5];
  int iStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  uint auStack_b4 [26];
  uint auStack_4c [4];
  uint uStack_3c;
  uint uStack_38;
  uint uStack_34;
  uint uStack_14;
  
  uStack_bc = 0x140;
  uStack_b8 = 0x140;
  auStack_b4[1] = 0x280;
  auStack_b4[2] = 0x280;
  auStack_b4[0] = 0x200;
  auStack_b4[3] = 800;
  auStack_b4[4] = 0x400;
  auStack_b4[5] = 0x500;
  auStack_b4[6] = 200;
  auStack_b4[7] = 0xf0;
  auStack_b4[8] = 0x180;
  auStack_b4[9] = 400;
  auStack_b4[10] = 0x1e0;
  auStack_b4[0xb] = 600;
  auStack_b4[0xc] = 0x300;
  auStack_b4[0xd] = 0x400;
  iStack_c0 = GetSystemMetrics(0);
  auStack_d4[3] = GetSystemMetrics(1);
  if (*(int *)(param_1 + 0xa0) == 0) {
    *(undefined4 *)(param_1 + 0x2f8c) = 0;
  }
  if (*(int *)(param_1 + 0x2f8c) != 0) {
    if (DAT_100bed3c != (int *)0x0) {
      (**(code **)(*DAT_100bed3c + 8))(DAT_100bed3c);
      DAT_100bed3c = (int *)0x0;
    }
    puVar6 = auStack_b4 + 0xe;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    auStack_b4[0xe] = 0x7c;
    auStack_b4[0xf] = 1;
    uStack_14 = DAT_10025e0c | 0x2200;
    iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,auStack_b4 + 0xe,&DAT_100bed3c,0);
    if (iVar5 != 0) {
      *(undefined4 *)(param_1 + 0x2f8c) = 0;
      return;
    }
    puVar6 = auStack_b4 + 10;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    auStack_b4[10] = 0x7c;
    (**(code **)(*DAT_100bed3c + 0x58))(DAT_100bed3c,auStack_b4 + 10);
    if (((auStack_4c[3] == 0x10) || (auStack_4c[3] == 0x18)) || (auStack_4c[3] == 0x20)) {
      unaff_EDI = *(uint *)(param_1 + 0xa0);
    }
    if (unaff_EDI < unaff_EDI + 8) {
      iVar5 = unaff_EDI * 4;
      puVar6 = (uint *)(unaff_EDI * 0x50 + 0xb4 + param_1);
      uVar4 = unaff_EDI;
      do {
        iVar3 = iVar5 + unaff_EDI * -4;
        uVar1 = *(uint *)((int)auStack_d4 + iVar3);
        if ((unaff_EBX <= uVar1) || (uVar2 = *(uint *)((int)auStack_b4 + iVar3), unaff_ESI <= uVar2)
           ) break;
        puVar6[-2] = uVar1;
        *puVar6 = uVar2;
        puVar6[0x10] = 1;
        puVar6[1] = auStack_4c[3];
        puVar6[-1] = auStack_b4[0xc];
        puVar7 = auStack_4c;
        puVar8 = puVar6 + 8;
        for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar8 = *puVar7;
          puVar7 = puVar7 + 1;
          puVar8 = puVar8 + 1;
        }
        thunk_FUN_10003320(uStack_3c,(int *)(puVar6 + 2),(int *)(puVar6 + 5));
        thunk_FUN_10003320(uStack_38,(int *)(puVar6 + 3),(int *)(puVar6 + 6));
        thunk_FUN_10003320(uStack_34,(int *)(puVar6 + 4),(int *)(puVar6 + 7));
        iVar5 = iVar5 + 4;
        *(int *)(param_1 + 0xa0) = *(int *)(param_1 + 0xa0) + 1;
        uVar4 = uVar4 + 1;
        puVar6 = puVar6 + 0x14;
      } while (uVar4 < unaff_EDI + 8);
    }
    if (DAT_100bed3c != (int *)0x0) {
      (**(code **)(*DAT_100bed3c + 8))(DAT_100bed3c);
      DAT_100bed3c = (int *)0x0;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011c2 thunk_FUN_100045d0
 * Signature and identifiers may be inferred. Body: 100011c2-100011c6
 * Decompiler message: 
 */

undefined4 thunk_FUN_100045d0(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_100045d0();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100011c7 thunk_FUN_10002120
 * Signature and identifiers may be inferred. Body: 100011c7-100011cb
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10002120(undefined4 param_1)

{
  FUN_10002120(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100013a0 FUN_100013a0
 * Signature and identifiers may be inferred. Body: 100013a0-10001438
 * Decompiler message: 
 */

void __cdecl FUN_100013a0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  thunk_FUN_10001470();
  iVar2 = DirectDrawCreate(&DAT_10025e20 + param_1 * 0xbf1,&DAT_100bed30,0);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(pcVar3);
  }
  iVar2 = (**(code **)*DAT_100bed30)(DAT_100bed30,&DAT_100180d0,&DAT_100bed34);
  if (iVar2 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Invalid_DirectX_version__Must_be_1001ca30);
  }
  (**(code **)(*DAT_100bed34 + 0x50))(DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),8);
  (**(code **)*DAT_100bed30)(DAT_100bed30,&DAT_100183f0,&DAT_100bed38);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001470 FUN_10001470
 * Signature and identifiers may be inferred. Body: 10001470-100014bf
 * Decompiler message: 
 */

void FUN_10001470(void)

{
  if (DAT_100bed34 != (int *)0x0) {
    (**(code **)(*DAT_100bed34 + 0x50))(DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),8);
  }
  if (DAT_100bed38 != (int *)0x0) {
    (**(code **)(*DAT_100bed38 + 8))(DAT_100bed38);
    DAT_100bed38 = (int *)0x0;
  }
  if (DAT_100bed30 != (int *)0x0) {
    (**(code **)(*DAT_100bed30 + 8))(DAT_100bed30);
    DAT_100bed30 = (int *)0x0;
  }
  DAT_100bed54 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100014e0 FUN_100014e0
 * Signature and identifiers may be inferred. Body: 100014e0-10001561
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_100014e0(int param_1)

{
  int iVar1;
  
  DAT_10025cbc = param_1;
  DAT_10025d1c = thunk_FUN_10003390(param_1);
  DAT_10025d20 = 1;
  iVar1 = param_1 * 0x2fc4;
  _DAT_10025e14 = *(undefined4 *)(&DAT_10028dd0 + iVar1);
  DAT_10025d24 = *(undefined4 *)(&DAT_10028db0 + iVar1);
  _DAT_10025ca8 = *(undefined4 *)(&DAT_10025e30 + iVar1);
  _DAT_10025cac = *(undefined4 *)(&DAT_10025e34 + iVar1);
  _DAT_10025cb0 = *(undefined4 *)(&DAT_10025e38 + iVar1);
  DAT_10025e0c = *(undefined4 *)(&DAT_10028dc8 + iVar1);
  _DAT_10025cb4 = *(undefined4 *)(&DAT_10025e3c + iVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100015a0 FUN_100015a0
 * Signature and identifiers may be inferred. Body: 100015a0-10001684
 * Decompiler message: 
 */

void __cdecl FUN_100015a0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (DAT_10025d10 != 0) {
    GetWindowRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10022cb0);
    GetClientRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10025c98);
    GetClientRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10025c88);
    ClientToScreen(*(HWND *)(DAT_100de130 + 4),(LPPOINT)&DAT_10025c88);
    ClientToScreen(*(HWND *)(DAT_100de130 + 4),(LPPOINT)&DAT_10025c90);
    iVar1 = GetSystemMetrics(0x20);
    iVar1 = DAT_10025cc0 + iVar1 * 2;
    iVar2 = GetSystemMetrics(0x21);
    iVar3 = GetSystemMetrics(4);
    iVar2 = DAT_10025cc8 + iVar3 + iVar2 * 2;
    iVar3 = DAT_10022cb4;
    iVar4 = DAT_10022cb0;
    if (param_1 != 0) {
      iVar4 = GetSystemMetrics(0);
      iVar3 = GetSystemMetrics(1);
      iVar3 = (iVar3 - iVar2) / 2;
      iVar4 = (iVar4 - iVar1) / 2;
    }
    SetWindowPos(*(HWND *)(DAT_100de130 + 4),(HWND)0xfffffffe,iVar4,iVar3,iVar1,iVar2,0x40);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100016d0 FUN_100016d0
 * Signature and identifiers may be inferred. Body: 100016d0-10001a27
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100016d0(int param_1)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int **ppiVar7;
  undefined4 *puVar8;
  int *apiStack_e8 [5];
  int iStack_d4;
  int *piStack_d0;
  int *piStack_cc;
  undefined4 uStack_c8;
  int **ppiStack_c4;
  undefined4 uStack_c0;
  int *piStack_bc;
  undefined1 *puStack_b8;
  undefined4 *puStack_b4;
  undefined4 uStack_b0;
  int *piStack_ac;
  undefined4 uStack_a8;
  undefined4 auStack_6c [2];
  undefined4 uStack_64;
  uint uStack_30;
  
  iVar5 = DAT_10025cbc * 0x2fc4;
  if ((&DAT_10025ec0)[DAT_10025cbc * 0xbf1] == 0) {
    return 0;
  }
  iVar4 = param_1 * 0x50;
  DAT_10025d10 = *(int *)(&DAT_10025f14 + iVar5 + iVar4);
  uStack_a8 = 0x10001726;
  thunk_FUN_100013a0(DAT_10025cbc);
  if (DAT_100bed40 != (int *)0x0) {
    uStack_a8 = 0x10001738;
    (**(code **)(*DAT_100bed40 + 8))();
    DAT_100bed40 = (int *)0x0;
  }
  if (DAT_100bed3c != (int *)0x0) {
    uStack_a8 = 0x1000174d;
    (**(code **)(*DAT_100bed3c + 8))();
    DAT_100bed3c = (int *)0x0;
  }
  if (DAT_100bed44 != (int *)0x0) {
    uStack_a8 = 0x10001762;
    (**(code **)(*DAT_100bed44 + 8))();
    DAT_100bed44 = (int *)0x0;
  }
  if (DAT_10025d10 == 0) {
    uStack_a8 = *(undefined4 *)(DAT_100de130 + 4);
    piStack_ac = DAT_100bed34;
    uStack_b0 = 0x100018e0;
    (**(code **)(*DAT_100bed34 + 0x50))();
    puStack_b8 = *(undefined1 **)(&DAT_10025ed8 + iVar5 + iVar4);
    uStack_b0 = 0;
    puStack_b4 = (undefined4 *)0x0;
    piStack_bc = *(int **)(&DAT_10025ed4 + iVar5 + iVar4);
    uStack_c0 = *(undefined4 *)(&DAT_10025ecc + iVar5 + iVar4);
    ppiStack_c4 = (int **)DAT_100bed34;
    uStack_c8 = 0x10001905;
    iVar5 = (**(code **)(*DAT_100bed34 + 0x54))();
    ppiVar7 = apiStack_e8;
    for (iVar3 = 0x1f; iVar3 != 0; iVar3 = iVar3 + -1) {
      *ppiVar7 = (int *)0x0;
      ppiVar7 = ppiVar7 + 1;
    }
    apiStack_e8[0] = (int *)0x7c;
    apiStack_e8[1] = (int *)0x21;
    DAT_100bed3c = (int *)0x0;
    while( true ) {
      if (DAT_10025d18 == 0) {
        puVar6 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar2 = thunk_FUN_10003470(iVar5);
        (*(code *)*puVar6)(s_Error_creating_flipping_chain_____1001ca6c,pcVar2);
      }
      iStack_d4 = DAT_10025d18;
      iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,apiStack_e8,&DAT_100bed3c,0);
      if (iVar5 == -0x7789fe84) goto LAB_10001a09;
      if (iVar5 == 0) break;
      DAT_10025d18 = DAT_10025d18 + -1;
    }
    auStack_6c[0] = 4;
    (**(code **)(*DAT_100bed3c + 0x30))(DAT_100bed3c,auStack_6c,&DAT_100bed40);
    piVar1 = DAT_100bed3c;
    puVar6 = (undefined4 *)(&DAT_10025ecc + DAT_10025cbc * 0x2fc4 + iVar4);
    puVar8 = &DAT_10025cc0;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    (**(code **)*piVar1)(piVar1,&DAT_100181b0,&DAT_100bed50);
    DAT_100bed54 = 1;
    thunk_FUN_10001d80();
  }
  else {
    DAT_10025cc0 = *(undefined4 *)(&DAT_10025ecc + iVar5 + iVar4);
    DAT_10025cc8 = *(int **)(&DAT_10025ed4 + iVar5 + iVar4);
    uStack_a8 = 0x10001798;
    thunk_FUN_100015a0(1);
    uStack_a8 = *(undefined4 *)(DAT_100de130 + 4);
    piStack_ac = DAT_100bed34;
    uStack_b0 = 0x100017b5;
    (**(code **)(*DAT_100bed34 + 0x50))();
    uStack_b0 = 0;
    puVar6 = (undefined4 *)&stack0xffffff68;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    puStack_b8 = &stack0xffffff68;
    puStack_b4 = &DAT_100bed3c;
    piStack_bc = DAT_100bed34;
    uStack_c0 = 0x100017f5;
    uStack_30 = DAT_10025e0c | 0x200;
    (**(code **)(*DAT_100bed34 + 0x18))();
    ppiStack_c4 = &piStack_ac;
    uStack_c0 = 0;
    uStack_c8 = 0;
    piStack_cc = DAT_100bed34;
    piStack_d0 = (int *)0x10001809;
    (**(code **)(*DAT_100bed34 + 0x10))();
    piStack_d0 = *(int **)(DAT_100de130 + 4);
    iStack_d4 = 0;
    apiStack_e8[4] = piStack_bc;
    apiStack_e8[3] = (int *)0x1000181f;
    (**(code **)(*piStack_bc + 0x20))();
    apiStack_e8[3] = (int *)uStack_c8;
    apiStack_e8[2] = DAT_100bed3c;
    apiStack_e8[1] = (int *)0x1000182f;
    (**(code **)(*DAT_100bed3c + 0x70))();
    if (piStack_d0 != (int *)0x0) {
      apiStack_e8[1] = piStack_d0;
      apiStack_e8[0] = (int *)0x1000183d;
      (**(code **)(*piStack_d0 + 8))();
      piStack_d0 = (int *)0x0;
    }
    ppiStack_c4 = (int **)DAT_10025cc8;
    uStack_c0 = DAT_10025cc0;
    apiStack_e8[1] = (int *)0x0;
    uStack_c8 = 7;
    uStack_64 = 0x2040;
    apiStack_e8[0] = (int *)&DAT_100bed40;
    (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,&piStack_cc);
    piVar1 = DAT_100bed3c;
    DAT_100bed54 = 1;
    puVar6 = (undefined4 *)(&DAT_10025ecc + DAT_10025cbc * 0x2fc4 + iVar4);
    puVar8 = &DAT_10025cc0;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    (**(code **)*piVar1)(piVar1,&DAT_100181b0,&DAT_100bed50);
  }
  iVar5 = thunk_FUN_10004b20();
  if (iVar5 != 0) {
    return 1;
  }
LAB_10001a09:
  thunk_FUN_10001470();
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001b10 FUN_10001b10
 * Signature and identifiers may be inferred. Body: 10001b10-10001b50
 * Decompiler message: 
 */

undefined4 FUN_10001b10(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 unaff_EDI;
  undefined4 local_7c [4];
  undefined4 uStack_6c;
  
  puVar1 = local_7c;
  for (iVar2 = 0x1b; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  local_7c[0] = 0x6c;
  (**(code **)(*DAT_100bed40 + 100))(DAT_100bed40,0,local_7c,1,0);
  DAT_10025cc4 = unaff_EDI;
  return uStack_6c;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001b80 FUN_10001b80
 * Signature and identifiers may be inferred. Body: 10001b80-10001b90
 * Decompiler message: 
 */

void FUN_10001b80(void)

{
  (**(code **)(*DAT_100bed40 + 0x80))(DAT_100bed40,0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001bb0 FUN_10001bb0
 * Signature and identifiers may be inferred. Body: 10001bb0-10001d13
 * Decompiler message: 
 */

void FUN_10001bb0(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 auStack_68 [4];
  undefined4 local_64 [20];
  undefined4 local_14;
  
  if (DAT_100bed54 != 0) {
    puVar3 = local_64;
    for (iVar2 = 0x19; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    local_14 = 0;
    local_64[0] = 100;
    iVar2 = (**(code **)(*DAT_100bed44 + 0x60))(DAT_100bed44);
    if (iVar2 == -0x7789fe3e) {
      (**(code **)(*DAT_100bed44 + 0x6c))(DAT_100bed44);
    }
    if ((300 < DAT_10025cc0) &&
       (iVar2 = (**(code **)(*DAT_100bed44 + 0x14))
                          (DAT_100bed44,&stack0xffffff88,0,0,0x3000000,auStack_68), iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_ZBuffer_Clear_failed___s__1001cad0,pcVar1);
    }
    if (DAT_10025d10 == 0) {
      iVar2 = (**(code **)(*DAT_100bed3c + 0x60))(DAT_100bed3c);
      if (iVar2 == -0x7789fe3e) {
        (**(code **)(*DAT_100bed3c + 0x6c))(DAT_100bed3c);
      }
      iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      while (iVar2 == -0x7789fde4) {
        iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      }
    }
    else if ((300 < DAT_10025ca0 - DAT_10025c98) &&
            (iVar2 = (**(code **)(*DAT_100bed3c + 0x14))
                               (DAT_100bed3c,&DAT_10025c88,DAT_100bed40,&DAT_10025c98,0x1000000,0),
            iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_Windowed_Mode_Blit_failed___s__1001caa8,pcVar1);
      return;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001d80 FUN_10001d80
 * Signature and identifiers may be inferred. Body: 10001d80-10001e32
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10001d80(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  float10 fVar4;
  float10 extraout_ST0;
  float10 fVar5;
  longlong lVar6;
  int local_604;
  undefined2 local_600;
  undefined2 local_5fe [255];
  undefined2 local_400;
  undefined2 local_3fe [255];
  undefined2 local_200;
  undefined2 local_1fe [255];
  
  fVar4 = (float10)1.0 / (float10)_DAT_10025d14;
  local_600 = 0;
  local_400 = 0;
  local_200 = 0;
  local_604 = 1;
  puVar2 = local_3fe;
  iVar3 = 0xff;
  do {
    fVar5 = (float10)log2((float10)local_604 * (float10)0.00390625);
    fVar5 = (float10)1.4426950408889634 * (float10)0.6931471805599453 * fVar5 * fVar4;
    fVar4 = ROUND(fVar5);
    fVar5 = (float10)f2xm1(fVar5 - fVar4);
    fscale((float10)1 + fVar5,fVar4);
    lVar6 = __ftol();
    uVar1 = (undefined2)lVar6;
    puVar2[-0x100] = uVar1;
    *puVar2 = uVar1;
    puVar2[0x100] = uVar1;
    local_604 = local_604 + 1;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + -1;
    fVar4 = extraout_ST0;
  } while (iVar3 != 0);
  (**(code **)(*DAT_100bed50 + 0x10))(DAT_100bed50,0,&local_600);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001e70 FUN_10001e70
 * Signature and identifiers may be inferred. Body: 10001e70-10001f57
 * Decompiler message: 
 */

void __cdecl FUN_10001e70(undefined4 param_1,uint param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uStack_8c;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64 [14];
  uint uStack_2c;
  uint local_14;
  uint uStack_c;
  
  puVar2 = local_64;
  for (iVar1 = 0x19; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  local_64[0] = 100;
  uStack_8c = 0x10001eae;
  local_14 = thunk_FUN_10002070(param_2 >> 0x10 & 0xff,param_2 >> 8 & 0xff,param_2 & 0xff);
  local_6c = DAT_10025cc0;
  local_74 = 0;
  local_70 = 0;
  local_68 = param_1;
  uStack_8c = 0;
  (**(code **)(*DAT_100bed40 + 0x14))(DAT_100bed40,&local_74);
  uStack_2c = thunk_FUN_10002070(uStack_c >> 0x10 & 0xff,uStack_c >> 8 & 0xff,uStack_c & 0xff);
  uStack_8c = 0;
  (**(code **)(*DAT_100bed40 + 0x14))(DAT_100bed40,&uStack_8c,0,0,0x1000400,&stack0xffffff84);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001fa0 FUN_10001fa0
 * Signature and identifiers may be inferred. Body: 10001fa0-1000200c
 * Decompiler message: 
 */

void __cdecl FUN_10001fa0(LPCSTR param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  LPCSTR pCVar4;
  int unaff_retaddr;
  HDC hdc;
  int local_4;
  
  hdc = DAT_100bed40;
  iVar2 = (**(code **)(DAT_100bed40->unused + 0x44))(DAT_100bed40,&local_4);
  if (iVar2 == 0) {
    SetBkMode(hdc,1);
    SetTextColor(hdc,0xffff);
    uVar3 = 0xffffffff;
    pCVar4 = param_1;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      cVar1 = *pCVar4;
      pCVar4 = pCVar4 + 1;
    } while (cVar1 != '\0');
    TextOutA(hdc,local_4,unaff_retaddr,param_1,~uVar3 - 1);
    (**(code **)(DAT_100bed40->unused + 0x68))(DAT_100bed40,hdc);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002030 FUN_10002030
 * Signature and identifiers may be inferred. Body: 10002030-1000205c
 * Decompiler message: 
 */

void __cdecl
FUN_10002030(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x1f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[1] = param_2;
  *param_1 = 0x7c;
  param_1[0x1a] = param_3;
  param_1[0x1b] = param_4;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002070 FUN_10002070
 * Signature and identifiers may be inferred. Body: 10002070-100020c4
 * Decompiler message: 
 */

uint __cdecl FUN_10002070(uint param_1,uint param_2,uint param_3)

{
  return (param_3 >> (8U - (char)DAT_10025ce4 & 0x1f)) << ((byte)DAT_10025cd8 & 0x1f) |
         (param_2 >> (8U - (char)DAT_10025ce0 & 0x1f)) << ((byte)DAT_10025cd4 & 0x1f) |
         (param_1 >> (8U - (char)DAT_10025cdc & 0x1f)) << ((byte)DAT_10025cd0 & 0x1f);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100020f0 FUN_100020f0
 * Signature and identifiers may be inferred. Body: 100020f0-10002100
 * Decompiler message: 
 */

void __cdecl FUN_100020f0(undefined4 param_1)

{
  (**(code **)(*DAT_100bed40 + 0x44))(DAT_100bed40,param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002120 FUN_10002120
 * Signature and identifiers may be inferred. Body: 10002120-10002130
 * Decompiler message: 
 */

void __cdecl FUN_10002120(undefined4 param_1)

{
  (**(code **)(*DAT_100bed40 + 0x68))(DAT_100bed40,param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002150 FUN_10002150
 * Signature and identifiers may be inferred. Body: 10002150-1000218a
 * Decompiler message: 
 */

void __cdecl FUN_10002150(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_10 = param_1;
  local_c = 0;
  local_8 = 0;
  local_4 = 0;
  (**(code **)(*DAT_100bed34 + 0x5c))(DAT_100bed34,&local_10,param_2,param_3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100021a0 FUN_100021a0
 * Signature and identifiers may be inferred. Body: 100021a0-10002644
 * Decompiler message: 
 */

void FUN_100021a0(void)

{
  int iVar1;
  undefined4 *puVar2;
  char *pcVar3;
  undefined4 *puStack_5d0;
  undefined4 uStack_5cc;
  uint uStack_5a8;
  undefined4 local_5a4 [92];
  undefined1 auStack_434 [1020];
  int iStack_38;
  int iStack_34;
  int iStack_8;
  
  puVar2 = local_5a4;
  for (iVar1 = 0x5f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puStack_5d0 = local_5a4;
  local_5a4[0] = 0x17c;
  uStack_5cc = 0;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x2c))(DAT_100bed34);
  if (iVar1 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_get_caps__enum_cpp__1001cd7c);
  }
  if ((uStack_5a8 & 0x80000) == 0) {
    *(undefined4 *)(iStack_8 + 0x2f8c) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2f8c) = 1;
  }
  if ((uStack_5a8 & 0x20000) == 0) {
    *(undefined4 *)(iStack_8 + 0x2f90) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2f90) = 1;
  }
  *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x6c))(DAT_100bed34,auStack_434,0);
  if (iVar1 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_get_device_identifier__1001cd58);
  }
  (**(code **)(DAT_100de130 + 8))(s_D3D__dwVendorId_0x_08X__dwDevice_1001cd24,iStack_38,iStack_34);
  uStack_5cc = 0;
  puStack_5d0 = (undefined4 *)0x0;
  thunk_FUN_10002150(&PTR_caseD_8876081c_10004000,&puStack_5d0,&uStack_5cc);
  puVar2 = puStack_5d0;
  *(undefined4 *)(iStack_8 + 0x2f98) = uStack_5cc;
  uStack_5cc = 0;
  puStack_5d0 = (undefined4 *)0x0;
  thunk_FUN_10002150(&LAB_10001000,&puStack_5d0,&uStack_5cc);
  *(undefined4 *)(iStack_8 + 0x2f9c) = uStack_5cc;
  *(undefined4 *)(iStack_8 + 0x2fb4) = 0;
  *(undefined4 *)(iStack_8 + 0x2fb8) = 0x1000;
  if (ABS((float10)(uint)((int)puVar2 - (int)puStack_5d0)) <= (float10)((uint)puVar2 >> 2)) {
    *(undefined4 *)(iStack_8 + 0x2fa0) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2fa0) = 1;
    *(int *)(iStack_8 + 0x2f98) = *(int *)(iStack_8 + 0x2f98) - (int)puStack_5d0;
  }
  *(int *)(iStack_8 + 0x2fc0) = iStack_34;
  *(int *)(iStack_8 + 0x2fbc) = iStack_38;
  if (iStack_38 == 0x5333) {
    if (iStack_34 == 0x8a22) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__S3_SAVAGE_4_1001cd0c);
      *(undefined4 *)(iStack_8 + 0x2fb8) = 0x500;
      return;
    }
  }
  else if (iStack_38 == 0x1002) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_video_card_1001ccf0);
    if ((((iStack_34 == 0x4742) || (iStack_34 == 0x4744)) || (iStack_34 == 0x4749)) ||
       (iStack_34 == 0x4750)) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_Rage_Pro_1001ccc0);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 1;
      *(undefined4 *)(iStack_8 + 0x2fb4) = 1;
      return;
    }
    if (iStack_34 == 0x5246) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_Rage_128_1001ccd8);
      return;
    }
  }
  else if (iStack_38 == 0x121a) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_video_card_1001cca4);
    if (iStack_34 == 1) {
      pcVar3 = s_D3D__3dfx_Voodoo_1001cc8c;
LAB_10002422:
      (**(code **)(DAT_100de130 + 8))(pcVar3);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 1;
      *(undefined4 *)(iStack_8 + 0x2fb4) = 1;
      return;
    }
    if (iStack_34 == 2) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo2_1001cc74);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
      return;
    }
    if (iStack_34 == 3) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo_Banshee_1001cc54);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
      return;
    }
    if (iStack_34 == 5) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo3_1001cc3c);
      *(undefined4 *)(iStack_8 + 0x2fb8) = 0x500;
      return;
    }
  }
  else if (iStack_38 == 0x8086) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__Intel_video_card_1001cc20);
    if (iStack_34 == 0x7800) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__Intel_i740_1001cc0c);
      return;
    }
  }
  else {
    if (iStack_38 == 0x10de) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__NVidia_video_card_1001cbf0);
      if ((iStack_34 == 0x18) || (iStack_34 == 0x19)) {
        pcVar3 = s_D3D__Riva_128_1001cb5c;
        goto LAB_10002422;
      }
      if (iStack_34 == 0x20) {
        pcVar3 = s_D3D__Riva_TNT_1001cbdc;
      }
      else {
        if (iStack_34 == 0x28) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Riva_TNT2_1001cbc8);
          return;
        }
        if (iStack_34 == 0x29) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Riva_TNT2_Ultra_1001cbac);
          return;
        }
        if ((iStack_34 == 0x100) || (iStack_34 == 0x101)) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__NVidia_GeForce256_1001cb70);
          return;
        }
        if (iStack_34 != 0x150) {
          return;
        }
        pcVar3 = s_D3D__NVidia_GeForce2_GTS_1001cb8c;
      }
    }
    else {
      if (iStack_38 == 0x102b) {
        (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_video_card_1001cb40);
        if (iStack_34 == 0x521) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_G200_1001cb28);
          return;
        }
        if (iStack_34 != 0x525) {
          return;
        }
        (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_G400_1001cb10);
        return;
      }
      pcVar3 = s_D3D__Direct3D_accelerator_1001caf0;
    }
    (**(code **)(DAT_100de130 + 8))(pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002780 FUN_10002780
 * Signature and identifiers may be inferred. Body: 10002780-10002a06
 * Decompiler message: 
 */

void __cdecl FUN_10002780(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint unaff_EBX;
  uint *puVar6;
  uint unaff_ESI;
  uint *puVar7;
  uint unaff_EDI;
  uint *puVar8;
  uint auStack_d4 [5];
  int local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  uint local_b4 [26];
  uint auStack_4c [4];
  uint uStack_3c;
  uint uStack_38;
  uint uStack_34;
  uint uStack_14;
  
  local_bc = 0x140;
  local_b8 = 0x140;
  local_b4[1] = 0x280;
  local_b4[2] = 0x280;
  local_b4[0] = 0x200;
  local_b4[3] = 800;
  local_b4[4] = 0x400;
  local_b4[5] = 0x500;
  local_b4[6] = 200;
  local_b4[7] = 0xf0;
  local_b4[8] = 0x180;
  local_b4[9] = 400;
  local_b4[10] = 0x1e0;
  local_b4[0xb] = 600;
  local_b4[0xc] = 0x300;
  local_b4[0xd] = 0x400;
  local_c0 = GetSystemMetrics(0);
  auStack_d4[3] = GetSystemMetrics(1);
  if (*(int *)(param_1 + 0xa0) == 0) {
    *(undefined4 *)(param_1 + 0x2f8c) = 0;
  }
  if (*(int *)(param_1 + 0x2f8c) != 0) {
    if (DAT_100bed3c != (int *)0x0) {
      (**(code **)(*DAT_100bed3c + 8))(DAT_100bed3c);
      DAT_100bed3c = (int *)0x0;
    }
    puVar6 = local_b4 + 0xe;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    local_b4[0xe] = 0x7c;
    local_b4[0xf] = 1;
    uStack_14 = DAT_10025e0c | 0x2200;
    iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,local_b4 + 0xe,&DAT_100bed3c,0);
    if (iVar5 != 0) {
      *(undefined4 *)(param_1 + 0x2f8c) = 0;
      return;
    }
    puVar6 = local_b4 + 10;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    local_b4[10] = 0x7c;
    (**(code **)(*DAT_100bed3c + 0x58))(DAT_100bed3c,local_b4 + 10);
    if (((auStack_4c[3] == 0x10) || (auStack_4c[3] == 0x18)) || (auStack_4c[3] == 0x20)) {
      unaff_EDI = *(uint *)(param_1 + 0xa0);
    }
    if (unaff_EDI < unaff_EDI + 8) {
      iVar5 = unaff_EDI * 4;
      puVar6 = (uint *)(unaff_EDI * 0x50 + 0xb4 + param_1);
      uVar4 = unaff_EDI;
      do {
        iVar3 = iVar5 + unaff_EDI * -4;
        uVar1 = *(uint *)((int)auStack_d4 + iVar3);
        if ((unaff_EBX <= uVar1) || (uVar2 = *(uint *)((int)local_b4 + iVar3), unaff_ESI <= uVar2))
        break;
        puVar6[-2] = uVar1;
        *puVar6 = uVar2;
        puVar6[0x10] = 1;
        puVar6[1] = auStack_4c[3];
        puVar6[-1] = local_b4[0xc];
        puVar7 = auStack_4c;
        puVar8 = puVar6 + 8;
        for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar8 = *puVar7;
          puVar7 = puVar7 + 1;
          puVar8 = puVar8 + 1;
        }
        thunk_FUN_10003320(uStack_3c,(int *)(puVar6 + 2),(int *)(puVar6 + 5));
        thunk_FUN_10003320(uStack_38,(int *)(puVar6 + 3),(int *)(puVar6 + 6));
        thunk_FUN_10003320(uStack_34,(int *)(puVar6 + 4),(int *)(puVar6 + 7));
        iVar5 = iVar5 + 4;
        *(int *)(param_1 + 0xa0) = *(int *)(param_1 + 0xa0) + 1;
        uVar4 = uVar4 + 1;
        puVar6 = puVar6 + 0x14;
      } while (uVar4 < unaff_EDI + 8);
    }
    if (DAT_100bed3c != (int *)0x0) {
      (**(code **)(*DAT_100bed3c + 8))(DAT_100bed3c);
      DAT_100bed3c = (int *)0x0;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002ac0 FUN_10002ac0
 * Signature and identifiers may be inferred. Body: 10002ac0-10002b76
 * Decompiler message: 
 */

undefined4 FUN_10002ac0(undefined4 *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_10025cb8;
  if (DAT_10025cb8 < 3) {
    if (param_1 == (undefined4 *)0x0) {
      iVar2 = DAT_10025cb8 * 0x2fc4;
      (&DAT_10025e20)[DAT_10025cb8 * 0xbf1] = 0;
      (&DAT_10025e24)[uVar1 * 0xbf1] = 0;
      *(undefined4 *)(&DAT_10025e28 + iVar2) = 0;
      *(undefined4 *)(&DAT_10025e2c + iVar2) = 0;
    }
    else {
      iVar2 = DAT_10025cb8 * 0x2fc4;
      (&DAT_10025e20)[DAT_10025cb8 * 0xbf1] = *param_1;
      (&DAT_10025e24)[uVar1 * 0xbf1] = param_1[1];
      *(undefined4 *)(&DAT_10025e28 + iVar2) = param_1[2];
      *(undefined4 *)(&DAT_10025e2c + iVar2) = param_1[3];
    }
    wsprintfA(&DAT_10025e40 + uVar1 * 0x2fc4,&DAT_1001cd9c,param_2);
    iVar2 = DAT_10025cb8 * 0xbf1;
    DAT_10025cb8 = DAT_10025cb8 + 1;
    (&DAT_10028dcc)[iVar2] = 0;
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002bb0 FUN_10002bb0
 * Signature and identifiers may be inferred. Body: 10002bb0-10002c34
 * Decompiler message: 
 */

void FUN_10002bb0(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  DAT_10025cb8 = 0;
  DirectDrawEnumerateA(thunk_FUN_10002ac0,0);
  if (DAT_100de0c0 != 0) {
    iVar1 = DAT_10025cb8 * 0x2fc4;
    puVar3 = &DAT_10025e20;
    puVar4 = &DAT_10025e20 + DAT_10025cb8 * 0xbf1;
    for (iVar2 = 0xbf1; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    wsprintfA(&DAT_10025e40 + iVar1,s__s_DX_Software_1001cda0,&DAT_10025e40 + iVar1);
    iVar1 = DAT_10025cb8 * 0xbf1;
    DAT_10025cb8 = DAT_10025cb8 + 1;
    (&DAT_10028dcc)[iVar1] = 1;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002c70 FUN_10002c70
 * Signature and identifiers may be inferred. Body: 10002c70-10002dba
 * Decompiler message: 
 */

undefined4
FUN_10002c70(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
            int param_6)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  uint local_18 [6];
  
  uVar3 = 0;
  bVar4 = *(int *)(param_4 + 8) != 0;
  local_18[3] = 0x10;
  local_18[4] = 0x18;
  local_18[5] = 0x20;
  local_18[0] = 1;
  local_18[1] = 2;
  local_18[2] = 4;
  if (bVar4 == (*(int *)(param_6 + 0x2fac) != 0)) {
    return 1;
  }
  if (!bVar4) {
    param_4 = param_5;
  }
  if ((*(byte *)(param_4 + 0x80) & 8) == 0) {
    return 1;
  }
  *(undefined4 *)(param_6 + 0xa8) = 0;
  *(undefined4 *)(param_6 + 0xa4) = 0;
  do {
    uVar1 = *(undefined4 *)((int)local_18 + uVar3 + 0xc);
    uVar2 = thunk_FUN_10003260(uVar1);
    if ((*(uint *)(param_4 + 0x9c) & uVar2) != 0) {
      *(uint *)(param_6 + 0xa4) = *(uint *)(param_6 + 0xa4) | *(uint *)((int)local_18 + uVar3);
    }
    uVar2 = thunk_FUN_10003260(uVar1);
    if ((*(uint *)(param_4 + 0xa0) & uVar2) != 0) {
      *(uint *)(param_6 + 0xa8) = *(uint *)(param_6 + 0xa8) | *(uint *)((int)local_18 + uVar3);
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0xc);
  if (bVar4) {
    *(undefined4 *)(param_6 + 0x2fa8) = 0x4000;
  }
  else {
    *(undefined4 *)(param_6 + 0x2fa8) = 0x800;
  }
  *(undefined4 *)(param_6 + 0x10) = *param_1;
  *(undefined4 *)(param_6 + 0x14) = param_1[1];
  *(undefined4 *)(param_6 + 0x18) = param_1[2];
  uVar1 = param_1[3];
  *(undefined4 *)(param_6 + 0x2fa4) = 1;
  *(undefined4 *)(param_6 + 0x1c) = uVar1;
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002e20 FUN_10002e20
 * Signature and identifiers may be inferred. Body: 10002e20-10002e52
 * Decompiler message: 
 */

void __cdecl FUN_10002e20(int param_1)

{
  int iVar1;
  
  *(undefined4 *)(param_1 + 0x2fa4) = 0;
  iVar1 = (**(code **)(*DAT_100bed38 + 0xc))(DAT_100bed38,thunk_FUN_10002c70,param_1);
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_EnumDevices_failed_1001cdb4);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10002e70 FUN_10002e70
 * Signature and identifiers may be inferred. Body: 10002e70-10002fb2
 * Decompiler message: 
 */

undefined4 FUN_10002e70(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  if (*(int *)(param_1 + 0x4c) == 0x40) {
    if (((*(int *)(param_1 + 0x54) == *(int *)(param_2 + 0x2f94)) &&
        (*(uint *)(param_2 + 0xa0) < 0x95)) &&
       (uVar2 = *(uint *)(param_1 + 0xc), uVar2 <= *(uint *)(param_2 + 0x2fb8))) {
      uVar3 = *(ushort *)(param_1 + 8) * uVar2 * *(int *)(param_1 + 0x54) >> 3;
      iVar4 = *(ushort *)(param_1 + 8) * uVar2 * 2;
      if (iVar4 + uVar3 * 2 < *(uint *)(param_2 + 0x2f98)) {
        iVar1 = *(uint *)(param_2 + 0xa0) * 0x50 + param_2;
        *(undefined4 *)(iVar1 + 0xf8) = 0;
        if (iVar4 + uVar3 * 3 < *(uint *)(param_2 + 0x2f98)) {
          *(undefined4 *)(iVar1 + 0xf8) = 1;
        }
        *(undefined4 *)(iVar1 + 0xf8) = 1;
        *(uint *)(iVar1 + 0xac) = (uint)*(ushort *)(param_1 + 0xc);
        *(uint *)(iVar1 + 0xb4) = (uint)*(ushort *)(param_1 + 8);
        *(uint *)(iVar1 + 0xb8) = (uint)*(byte *)(param_1 + 0x54);
        *(undefined4 *)(iVar1 + 0xb0) = *(undefined4 *)(param_1 + 0x10);
        puVar5 = (undefined4 *)(param_1 + 0x48);
        puVar6 = (undefined4 *)(iVar1 + 0xd4);
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        *(undefined4 *)(iVar1 + 0xf4) = 0;
        thunk_FUN_10003320(*(uint *)(param_1 + 0x58),(int *)(iVar1 + 0xbc),(int *)(iVar1 + 200));
        thunk_FUN_10003320(*(uint *)(param_1 + 0x5c),(int *)(iVar1 + 0xc0),(int *)(iVar1 + 0xcc));
        thunk_FUN_10003320(*(uint *)(param_1 + 0x60),(int *)(iVar1 + 0xc4),(int *)(iVar1 + 0xd0));
        *(int *)(param_2 + 0xa0) = *(int *)(param_2 + 0xa0) + 1;
      }
    }
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003020 FUN_10003020
 * Signature and identifiers may be inferred. Body: 10003020-100030cd
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10003020(int param_1)

{
  uint uVar1;
  uint local_18 [6];
  
  local_18[0] = 1;
  local_18[1] = 2;
  local_18[2] = 4;
  local_18[3] = 0x10;
  local_18[4] = 0x18;
  local_18[5] = 0x20;
  uVar1 = 0;
  do {
    if ((*(uint *)(param_1 + 0xa4) & *(uint *)((int)local_18 + uVar1)) != 0) {
      *(undefined4 *)(param_1 + 0x2f94) = *(undefined4 *)((int)local_18 + uVar1 + 0xc);
      _DAT_100de0b0 = *(undefined4 *)(param_1 + 0x10);
      _DAT_100de0b4 = *(undefined4 *)(param_1 + 0x14);
      _DAT_100de0b8 = *(undefined4 *)(param_1 + 0x18);
      _DAT_100de0bc = *(undefined4 *)(param_1 + 0x1c);
      (**(code **)(*DAT_100bed30 + 0x20))(DAT_100bed30,0,0,param_1,thunk_FUN_10002e70);
    }
    uVar1 = uVar1 + 4;
  } while (uVar1 < 0xc);
  if (*(int *)(param_1 + 0xa0) == 0) {
    *(undefined4 *)(param_1 + 0x2fa4) = 0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003100 FUN_10003100
 * Signature and identifiers may be inferred. Body: 10003100-10003163
 * Decompiler message: 
 */

undefined4 FUN_10003100(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  thunk_FUN_10002bb0();
  if (DAT_10025cb8 != 0) {
    uVar2 = 0;
    if (DAT_10025cb8 != 0) {
      puVar1 = &DAT_10025e20;
      do {
        thunk_FUN_10001470();
        thunk_FUN_100013a0(uVar2);
        thunk_FUN_100021a0();
        thunk_FUN_10002e20((int)puVar1);
        puVar1[0x28] = 0;
        thunk_FUN_10003020((int)puVar1);
        thunk_FUN_10002780((int)puVar1);
        uVar2 = uVar2 + 1;
        puVar1 = puVar1 + 0xbf1;
      } while (uVar2 < DAT_10025cb8);
    }
    return 1;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003190 FUN_10003190
 * Signature and identifiers may be inferred. Body: 10003190-100031ff
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10003190(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 local_1f8 [24];
  uint uStack_198;
  undefined4 uStack_15c;
  undefined4 local_fc [63];
  
  puVar2 = local_fc;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = local_1f8;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  local_fc[0] = 0xfc;
  local_1f8[0] = 0xfc;
  (**(code **)(*DAT_100bed48 + 0xc))(DAT_100bed48,local_1f8,local_fc);
  _DAT_10025d30 = uStack_15c;
  DAT_10025d2c = ~uStack_198 >> 0xe & 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003220 gap_routine_10003220
 * Signature and identifiers may be inferred. Body: 10003220-10003240
 * Decompiler message: 
 */

uint gap_routine_10003220(uint param_1)

{
  if ((param_1 & 0x400) != 0) {
    return 0x10;
  }
  if ((param_1 & 0x200) != 0) {
    return 0x18;
  }
  return param_1 >> 3 & 0x20;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003260 FUN_10003260
 * Signature and identifiers may be inferred. Body: 10003260-100032a5
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10003260(undefined4 param_1)

{
  switch(param_1) {
  case 1:
    return 0x4000;
  case 2:
    return 0x2000;
  default:
    return 0;
  case 4:
    return 0x1000;
  case 8:
    return 0x800;
  case 0x10:
    return 0x400;
  case 0x18:
    return 0x200;
  case 0x20:
    return 0x100;
  }
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003320 FUN_10003320
 * Signature and identifiers may be inferred. Body: 10003320-10003366
 * Decompiler message: 
 */

void __cdecl FUN_10003320(uint param_1,int *param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if (param_1 == 0) {
    *param_2 = 0;
    *param_3 = 0;
    return;
  }
  uVar2 = 1;
  iVar3 = 0;
  iVar4 = 0;
  uVar1 = param_1 & 1;
  while (uVar1 == 0) {
    uVar2 = uVar2 << 1;
    iVar4 = iVar4 + 1;
    uVar1 = param_1 & uVar2;
  }
  for (; (param_1 & uVar2) != 0; uVar2 = uVar2 << 1) {
    iVar3 = iVar3 + 1;
  }
  *param_2 = iVar4;
  *param_3 = iVar3;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003390 FUN_10003390
 * Signature and identifiers may be inferred. Body: 10003390-100033c7
 * Decompiler message: 
 */

int __cdecl FUN_10003390(int param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(&DAT_10025ec8 + param_1 * 0x2fc4);
  if ((uVar1 & 1) != 0) {
    return 0x10;
  }
  if ((uVar1 & 2) != 0) {
    return 0x18;
  }
  return (uVar1 & 4) << 3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100033e0 FUN_100033e0
 * Signature and identifiers may be inferred. Body: 100033e0-10003446
 * Decompiler message: 
 */

undefined4 FUN_100033e0(undefined4 *param_1,undefined4 *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = param_1[4];
  if (((uVar1 == 0) || (param_1[1] != 0x4400)) && (param_1[1] != 0x400)) {
    return 1;
  }
  uVar2 = param_2[4];
  if ((param_2[3] == uVar2) ||
     ((((0xe < param_1[3] - uVar1 && (param_1[3] - uVar1 < param_2[3] - uVar2)) &&
       ((uVar1 != 0 && (uVar1 <= uVar2)))) || ((uVar2 == 0 && (uVar1 != 0)))))) {
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10003470 FUN_10003470
 * Signature and identifiers may be inferred. Body: 10003470-10003a7d
 * Decompiler message: 
 */

char * __cdecl FUN_10003470(int param_1)

{
  if (param_1 < -0x7789fdb4) {
    if (param_1 == -0x7789fdb5) {
      return s_DDERR_WRONGMODE_1001d940;
    }
    if (param_1 < -0x7789fe81) {
      if (param_1 == -0x7789fe82) {
        return s_DDERR_OVERLAYCANTCLIP_1001de24;
      }
      if (param_1 < -0x7789ff2b) {
        if (param_1 == -0x7789ff2c) {
          return s_DDERR_NOCOOPERATIVELEVELSET_1001e048;
        }
        if (param_1 < -0x7789ffa0) {
          if (param_1 == -0x7789ffa1) {
            return s_DDERR_INCOMPATIBLEPRIMARY_1001e174;
          }
          if (param_1 < -0x7789fffa) {
            if (param_1 == -0x7789fffb) {
              return s_DDERR_ALREADYINITIALIZED_1001e21c;
            }
            if (param_1 < -0x7ffbfe0f) {
              if (param_1 == -0x7ffbfe10) {
                return s_DDERR_NOTINITIALIZED_1001e26c;
              }
              if (param_1 == -0x7fffbfff) {
                return s_DDERR_UNSUPPORTED_1001e288;
              }
              if (param_1 == -0x7fffbffb) {
                return s_DDERR_GENERIC_1001e2a0;
              }
            }
            else {
              if (param_1 == -0x7ff8fff2) {
                return s_DDERR_OUTOFMEMORY_1001e23c;
              }
              if (param_1 == -0x7ff8ffa9) {
                return s_DDERR_INVALIDPARAMS_1001e254;
              }
            }
          }
          else {
            switch(param_1) {
            case -0x7789fff6:
              return s_DDERR_CANNOTATTACHSURFACE_1001e1fc;
            case -0x7789ffec:
              return s_DDERR_CANNOTDETACHSURFACE_1001e1dc;
            case -0x7789ffd8:
              return s_DDERR_CURRENTLYNOTAVAIL_1001e1c0;
            case -0x7789ffc9:
              return s_DDERR_EXCEPTION_1001e1ac;
            case -0x7789ffa6:
              return s_DDERR_HEIGHTALIGN_1001e194;
            }
          }
        }
        else {
          switch(param_1) {
          case -0x7789ff9c:
            return s_DDERR_INVALIDCAPS_1001e15c;
          case -0x7789ff92:
            return s_DDERR_INVALIDCLIPLIST_1001e140;
          case -0x7789ff88:
            return s_DDERR_INVALIDMODE_1001e128;
          case -0x7789ff7e:
            return s_DDERR_INVALIDOBJECT_1001e110;
          case -0x7789ff6f:
            return s_DDERR_INVALIDPIXELFORMAT_1001e0f0;
          case -0x7789ff6a:
            return s_DDERR_INVALIDRECT_1001e0d8;
          case -0x7789ff60:
            return s_DDERR_LOCKEDSURFACES_1001e0bc;
          case -0x7789ff56:
            return s_DDERR_NO3D_1001e0ac;
          case -0x7789ff4c:
            return s_DDERR_NOALPHAHW_1001e098;
          case -0x7789ff33:
            return s_DDERR_NOCLIPLIST_1001e084;
          case -0x7789ff2e:
            return s_DDERR_NOCOLORCONVHW_1001e06c;
          }
        }
      }
      else {
        switch(param_1) {
        case -0x7789ff29:
          return s_DDERR_NOCOLORKEY_1001e034;
        case -0x7789ff24:
          return s_DDERR_NOCOLORKEYHW_1001e01c;
        case -0x7789ff22:
          return s_DDERR_NODIRECTDRAWSUPPORT_1001dffc;
        case -0x7789ff1f:
          return s_DDERR_NOEXCLUSIVEMODE_1001dfe0;
        case -0x7789ff1a:
          return s_DDERR_NOFLIPHW_1001dfcc;
        case -0x7789ff10:
          return s_DDERR_NOGDI_1001dfbc;
        case -0x7789ff06:
          return s_DDERR_NOMIRRORHW_1001dfa8;
        case -0x7789ff01:
          return s_DDERR_NOTFOUND_1001df94;
        case -0x7789fefc:
          return s_DDERR_NOOVERLAYHW_1001df7c;
        case -0x7789fef2:
          return s_DDERR_OVERLAPPINGRECTS_1001df60;
        case -0x7789fee8:
          return s_DDERR_NORASTEROPHW_1001df48;
        case -0x7789fede:
          return s_DDERR_NOROTATIONHW_1001df30;
        case -0x7789feca:
          return s_DDERR_NOSTRETCHHW_1001df18;
        case -0x7789fec4:
          return s_DDERR_NOT4BITCOLOR_1001df00;
        case -0x7789fec3:
          return s_DDERR_NOT4BITCOLORINDEX_1001dee4;
        case -0x7789fec0:
          return s_DDERR_NOT8BITCOLOR_1001decc;
        case -0x7789feb6:
          return s_DDERR_NOTEXTUREHW_1001deb4;
        case -0x7789feb1:
          return s_DDERR_NOVSYNCHW_1001dea0;
        case -0x7789feac:
          return s_DDERR_NOZBUFFERHW_1001de88;
        case -0x7789fea2:
          return s_DDERR_NOZOVERLAYHW_1001de70;
        case -0x7789fe98:
          return s_DDERR_OUTOFCAPS_1001de5c;
        case -0x7789fe84:
          return s_DDERR_OUTOFVIDEOMEMORY_1001de40;
        }
      }
    }
    else {
      switch(param_1) {
      case -0x7789fe80:
        return s_DDERR_OVERLAYCOLORKEYONLYONEACTI_1001ddf8;
      case -0x7789fe7d:
        return s_DDERR_PALETTEBUSY_1001dde0;
      case -0x7789fe70:
        return s_DDERR_COLORKEYNOTSET_1001ddc4;
      case -0x7789fe66:
        return s_DDERR_SURFACEALREADYATTACHED_1001dda0;
      case -0x7789fe5c:
        return s_DDERR_SURFACEALREADYDEPENDENT_1001dd7c;
      case -0x7789fe52:
        return s_DDERR_SURFACEBUSY_1001dd64;
      case -0x7789fe4d:
        return s_DDERR_CANTLOCKSURFACE_1001dd48;
      case -0x7789fe48:
        return s_DDERR_SURFACEISOBSCURED_1001dd2c;
      case -0x7789fe3e:
        return s_DDERR_SURFACELOST_1001dd14;
      case -0x7789fe34:
        return s_DDERR_SURFACENOTATTACHED_1001dcf4;
      case -0x7789fe2a:
        return s_DDERR_TOOBIGHEIGHT_1001dcdc;
      case -0x7789fe20:
        return s_DDERR_TOOBIGSIZE_1001dcc8;
      case -0x7789fe16:
        return s_DDERR_TOOBIGWIDTH_1001dcb0;
      case -0x7789fe02:
        return s_DDERR_UNSUPPORTEDFORMAT_1001dc94;
      case -0x7789fdf8:
        return s_DDERR_UNSUPPORTEDMASK_1001dc78;
      case -0x7789fdf7:
        return s_DDERR_INVALIDSTREAM_1001dc60;
      case -0x7789fde7:
        return s_DDERR_VERTICALBLANKINPROGRESS_1001dc3c;
      case -0x7789fde4:
        return s_DDERR_WASSTILLDRAWING_1001dc20;
      case -0x7789fdd0:
        return s_DDERR_XALIGN_1001dc10;
      case -0x7789fdcf:
        return s_DDERR_INVALIDDIRECTDRAWGUID_1001dbec;
      case -0x7789fdce:
        return s_DDERR_DIRECTDRAWALREADYCREATED_1001dbc4;
      case -0x7789fdcd:
        return s_DDERR_NODIRECTDRAWHW_1001dba8;
      case -0x7789fdcc:
        return s_DDERR_PRIMARYSURFACEALREADYEXIST_1001db80;
      case -0x7789fdcb:
        return s_DDERR_NOEMULATION_1001db68;
      case -0x7789fdca:
        return s_DDERR_REGIONTOOSMALL_1001db4c;
      case -0x7789fdc9:
        return s_DDERR_CLIPPERISUSINGHWND_1001db2c;
      case -0x7789fdc8:
        return s_DDERR_NOCLIPPERATTACHED_1001db10;
      case -0x7789fdc7:
        return s_DDERR_NOHWND_1001db00;
      case -0x7789fdc6:
        return s_DDERR_HWNDSUBCLASSED_1001dae4;
      case -0x7789fdc5:
        return s_DDERR_HWNDALREADYSET_1001dac8;
      case -0x7789fdc4:
        return s_DDERR_NOPALETTEATTACHED_1001daac;
      case -0x7789fdc3:
        return s_DDERR_NOPALETTEHW_1001da94;
      case -0x7789fdc2:
        return s_DDERR_BLTFASTCANTCLIP_1001da78;
      case -0x7789fdc1:
        return s_DDERR_NOBLTHW_1001da68;
      case -0x7789fdc0:
        return s_DDERR_NODDROPSHW_1001da54;
      case -0x7789fdbf:
        return s_DDERR_OVERLAYNOTVISIBLE_1001da38;
      case -0x7789fdbe:
        return s_DDERR_NOOVERLAYDEST_1001da20;
      case -0x7789fdbd:
        return s_DDERR_INVALIDPOSITION_1001da04;
      case -0x7789fdbc:
        return s_DDERR_NOTAOVERLAYSURFACE_1001d9e4;
      case -0x7789fdbb:
        return s_DDERR_EXCLUSIVEMODEALREADYSET_1001d9c0;
      case -0x7789fdba:
        return s_DDERR_NOTFLIPPABLE_1001d9a8;
      case -0x7789fdb9:
        return s_DDERR_CANTDUPLICATE_1001d990;
      case -0x7789fdb8:
        return s_DDERR_NOTLOCKED_1001d97c;
      case -0x7789fdb7:
        return s_DDERR_CANTCREATEDC_1001d964;
      case -0x7789fdb6:
        return s_DDERR_NODC_1001d954;
      }
    }
  }
  else if (param_1 < -0x7789fd93) {
    if (param_1 == -0x7789fd94) {
      return s_DDERR_DCALREADYCREATED_1001d85c;
    }
    switch(param_1) {
    case -0x7789fdb4:
      return s_DDERR_IMPLICITLYCREATED_1001d924;
    case -0x7789fdb3:
      return s_DDERR_NOTPALETTIZED_1001d90c;
    case -0x7789fdb2:
      return s_DDERR_UNSUPPORTEDMODE_1001d8f0;
    case -0x7789fdb1:
      return s_DDERR_NOMIPMAPHW_1001d8dc;
    case -0x7789fdb0:
      return s_DDERR_INVALIDSURFACETYPE_1001d8bc;
    case -0x7789fda8:
      return s_DDERR_NOOPTIMIZEHW_1001d8a4;
    case -0x7789fda7:
      return s_DDERR_NOTLOADED_1001d890;
    case -0x7789fda6:
      return s_DDERR_NOFOCUSWINDOW_1001d878;
    }
  }
  else if (param_1 < -0x7789fd1b) {
    if (param_1 == -0x7789fd1c) {
      return s_D3DERR_MATERIAL_CREATE_FAILED_1001d338;
    }
    switch(param_1) {
    case -0x7789fd8a:
      return s_DDERR_NONONLOCALVIDMEM_1001d840;
    case -0x7789fd80:
      return s_DDERR_CANTPAGELOCK_1001d828;
    case -0x7789fd6c:
      return s_DDERR_CANTPAGEUNLOCK_1001d80c;
    case -0x7789fd58:
      return s_DDERR_NOTPAGELOCKED_1001d7f4;
    case -0x7789fd4e:
      return s_DDERR_MOREDATA_1001d7e0;
    case -0x7789fd4d:
      return s_DDERR_EXPIRED_1001d7d0;
    case -0x7789fd49:
      return s_DDERR_VIDEONOTACTIVE_1001d7b4;
    case -0x7789fd45:
      return s_DDERR_DEVICEDOESNTOWNSURFACE_1001d790;
    case -0x7789fd44:
      return s_D3DERR_BADMAJORVERSION_1001d774;
    case -0x7789fd43:
      return s_D3DERR_BADMINORVERSION_1001d758;
    case -0x7789fd3f:
      return s_D3DERR_INVALID_DEVICE_1001d73c;
    case -0x7789fd3e:
      return s_D3DERR_INITFAILED_1001d724;
    case -0x7789fd3d:
      return s_D3DERR_DEVICEAGGREGATED_1001d708;
    case -0x7789fd3a:
      return s_D3DERR_EXECUTE_CREATE_FAILED_1001d6e4;
    case -0x7789fd39:
      return s_D3DERR_EXECUTE_DESTROY_FAILED_1001d6c0;
    case -0x7789fd38:
      return s_D3DERR_EXECUTE_LOCK_FAILED_1001d6a0;
    case -0x7789fd37:
      return s_D3DERR_EXECUTE_UNLOCK_FAILED_1001d67c;
    case -0x7789fd36:
      return s_D3DERR_EXECUTE_LOCKED_1001d660;
    case -0x7789fd35:
      return s_D3DERR_EXECUTE_NOT_LOCKED_1001d640;
    case -0x7789fd34:
      return s_D3DERR_EXECUTE_FAILED_1001d624;
    case -0x7789fd33:
      return s_D3DERR_EXECUTE_CLIPPED_FAILED_1001d600;
    case -0x7789fd30:
      return s_D3DERR_TEXTURE_NO_SUPPORT_1001d5e0;
    case -0x7789fd2f:
      return s_D3DERR_TEXTURE_CREATE_FAILED_1001d5bc;
    case -0x7789fd2e:
      return s_D3DERR_TEXTURE_DESTROY_FAILED_1001d598;
    case -0x7789fd2d:
      return s_D3DERR_TEXTURE_LOCK_FAILED_1001d578;
    case -0x7789fd2c:
      return s_D3DERR_TEXTURE_UNLOCK_FAILED_1001d554;
    case -0x7789fd2b:
      return s_D3DERR_TEXTURE_LOAD_FAILED_1001d534;
    case -0x7789fd2a:
      return s_D3DERR_TEXTURE_SWAP_FAILED_1001d514;
    case -0x7789fd29:
      return s_D3DERR_TEXTURE_LOCKED_1001d4f8;
    case -0x7789fd28:
      return s_D3DERR_TEXTURE_NOT_LOCKED_1001d4d8;
    case -0x7789fd27:
      return s_D3DERR_TEXTURE_GETSURF_FAILED_1001d4b4;
    case -0x7789fd26:
      return s_D3DERR_MATRIX_CREATE_FAILED_1001d490;
    case -0x7789fd25:
      return s_D3DERR_MATRIX_DESTROY_FAILED_1001d46c;
    case -0x7789fd24:
      return s_D3DERR_MATRIX_SETDATA_FAILED_1001d448;
    case -0x7789fd23:
      return s_D3DERR_MATRIX_GETDATA_FAILED_1001d424;
    case -0x7789fd22:
      return s_D3DERR_SETVIEWPORTDATA_FAILED_1001d400;
    case -0x7789fd21:
      return s_D3DERR_INVALIDCURRENTVIEWPORT_1001d3dc;
    case -0x7789fd20:
      return s_D3DERR_INVALIDPRIMITIVETYPE_1001d3b8;
    case -0x7789fd1f:
      return s_D3DERR_INVALIDVERTEXTYPE_1001d398;
    case -0x7789fd1e:
      return s_D3DERR_TEXTURE_BADSIZE_1001d37c;
    case -0x7789fd1d:
      return s_D3DERR_INVALIDRAMPTEXTURE_1001d35c;
    }
  }
  else if (param_1 < -0x7789f7ff) {
    if (param_1 == -0x7789f800) {
      return s_D3DERR_INVALIDVERTEXFORMAT_1001d09c;
    }
    switch(param_1) {
    case -0x7789fd1b:
      return s_D3DERR_MATERIAL_DESTROY_FAILED_1001d310;
    case -0x7789fd1a:
      return s_D3DERR_MATERIAL_SETDATA_FAILED_1001d2e8;
    case -0x7789fd19:
      return s_D3DERR_MATERIAL_GETDATA_FAILED_1001d2c0;
    case -0x7789fd18:
      return s_D3DERR_INVALIDPALETTE_1001d2a4;
    case -0x7789fd17:
      return s_D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY_1001d27c;
    case -0x7789fd16:
      return s_D3DERR_ZBUFF_NEEDS_VIDEOMEMORY_1001d254;
    case -0x7789fd15:
      return s_D3DERR_SURFACENOTINVIDMEM_1001d234;
    case -0x7789fd12:
      return s_D3DERR_LIGHT_SET_FAILED_1001d218;
    case -0x7789fd11:
      return s_D3DERR_LIGHTHASVIEWPORT_1001d1fc;
    case -0x7789fd10:
      return s_D3DERR_LIGHTNOTINTHISVIEWPORT_1001d1d8;
    case -0x7789fd08:
      return s_D3DERR_SCENE_IN_SCENE_1001d1bc;
    case -0x7789fd07:
      return s_D3DERR_SCENE_NOT_IN_SCENE_1001d19c;
    case -0x7789fd06:
      return s_D3DERR_SCENE_BEGIN_FAILED_1001d17c;
    case -0x7789fd05:
      return s_D3DERR_SCENE_END_FAILED_1001d160;
    case -0x7789fcfe:
      return s_D3DERR_INBEGIN_1001d14c;
    case -0x7789fcfd:
      return s_D3DERR_NOTINBEGIN_1001d134;
    case -0x7789fcfc:
      return s_D3DERR_NOVIEWPORTS_1001d11c;
    case -0x7789fcfb:
      return s_D3DERR_VIEWPORTDATANOTSET_1001d0fc;
    case -0x7789fcfa:
      return s_D3DERR_VIEWPORTHASNODEVICE_1001d0dc;
    case -0x7789fcf9:
      return s_D3DERR_NOCURRENTVIEWPORT_1001d0bc;
    }
  }
  else {
    switch(param_1) {
    case -0x7789f7fe:
      return s_D3DERR_COLORKEYATTACHED_1001d080;
    case -0x7789f7f4:
      return s_D3DERR_VERTEXBUFFEROPTIMIZED_1001d05c;
    case -0x7789f7f3:
      return s_D3DERR_VBUF_CREATE_FAILED_1001d03c;
    case -0x7789f7f2:
      return s_D3DERR_VERTEXBUFFERLOCKED_1001d01c;
    case -0x7789f7ea:
      return s_D3DERR_ZBUFFER_NOTPRESENT_1001cffc;
    case -0x7789f7e9:
      return s_D3DERR_STENCILBUFFER_NOTPRESENT_1001cfd4;
    case -0x7789f7e8:
      return s_D3DERR_WRONGTEXTUREFORMAT_1001cfb4;
    case -0x7789f7e7:
      return s_D3DERR_UNSUPPORTEDCOLOROPERATION_1001cf8c;
    case -0x7789f7e6:
      return s_D3DERR_UNSUPPORTEDCOLORARG_1001cf6c;
    case -0x7789f7e5:
      return s_D3DERR_UNSUPPORTEDALPHAOPERATION_1001cf44;
    case -0x7789f7e4:
      return s_D3DERR_UNSUPPORTEDALPHAARG_1001cf24;
    case -0x7789f7e3:
      return s_D3DERR_TOOMANYOPERATIONS_1001cf04;
    case -0x7789f7e2:
      return s_D3DERR_CONFLICTINGTEXTUREFILTER_1001cedc;
    case -0x7789f7e1:
      return s_D3DERR_UNSUPPORTEDFACTORVALUE_1001ceb8;
    case -0x7789f7df:
      return s_D3DERR_CONFLICTINGRENDERSTATE_1001ce94;
    case -0x7789f7de:
      return s_D3DERR_UNSUPPORTEDTEXTUREFILTER_1001ce6c;
    case -0x7789f7dd:
      return s_D3DERR_TOOMANYPRIMITIVES_1001ce4c;
    case -0x7789f7dc:
      return s_D3DERR_INVALIDMATRIX_1001ce30;
    case -0x7789f7db:
      return s_D3DERR_TOOMANYVERTICES_1001ce14;
    case -0x7789f7da:
      return s_D3DERR_CONFLICTINGTEXTUREPALETTE_1001cdec;
    }
  }
  FUN_10007203(&DAT_100de0c8,(byte *)s_Unknown_error__Code_0x_08X_1001cdcc);
  return &DAT_100de0c8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004360 gap_routine_10004360
 * Signature and identifiers may be inferred. Body: 10004360-10004381
 * Decompiler message: 
 */

int gap_routine_10004360(void)

{
  return (0 < (int)(&DAT_10025ec0)[DAT_10025cbc * 0xbf1]) - 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100043a0 FUN_100043a0
 * Signature and identifiers may be inferred. Body: 100043a0-100043ab
 * Decompiler message: 
 */

void __cdecl FUN_100043a0(int param_1)

{
  thunk_FUN_100014e0(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100043c0 FUN_100043c0
 * Signature and identifiers may be inferred. Body: 100043c0-1000440f
 * Decompiler message: 
 */

void __cdecl FUN_100043c0(int param_1,undefined4 param_2)

{
  int iVar1;
  
  DAT_10025d18 = param_2;
  iVar1 = thunk_FUN_100016d0(param_1);
  if (iVar1 == 0) {
    DAT_10025d18 = 1;
    while ((-1 < param_1 && (iVar1 = thunk_FUN_100016d0(param_1), iVar1 == 0))) {
      if (param_1 == 0) {
        (**(code **)(DAT_100de130 + 0xc))(s_Cant_initialize_selected_video_m_1001e3a4);
      }
      param_1 = param_1 + -1;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004430 FUN_10004430
 * Signature and identifiers may be inferred. Body: 10004430-1000448b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10004430(undefined4 param_1)

{
  uint uVar1;
  int *piVar2;
  
  DAT_100de0c0 = param_1;
  thunk_FUN_10003100();
  if (DAT_10025d20 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Rasterizer_initialized_again_wit_1001e3d4);
  }
  uVar1 = 0;
  _DAT_10025d14 = 0x3f800000;
  if (DAT_10025cb8 != 0) {
    piVar2 = &DAT_10028dc4;
    do {
      if (*piVar2 != 0) {
        return 1;
      }
      uVar1 = uVar1 + 1;
      piVar2 = piVar2 + 0xbf1;
    } while (uVar1 < DAT_10025cb8);
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100044b0 FUN_100044b0
 * Signature and identifiers may be inferred. Body: 100044b0-100044c9
 * Decompiler message: 
 */

void FUN_100044b0(void)

{
  thunk_FUN_10006280();
  thunk_FUN_10001470();
  DAT_10025d20 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100044e0 FUN_100044e0
 * Signature and identifiers may be inferred. Body: 100044e0-100044f7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_100044e0(undefined4 param_1)

{
  if (DAT_10025d24 != 0) {
    _DAT_10025d14 = param_1;
    thunk_FUN_10001d80();
    return;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004510 thunk_FUN_10001b10
 * Signature and identifiers may be inferred. Body: 10004510-10004514
 * Decompiler message: 
 */

undefined4 thunk_FUN_10001b10(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_10001b10();
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004530 thunk_FUN_10001b80
 * Signature and identifiers may be inferred. Body: 10004530-10004534
 * Decompiler message: 
 */

void thunk_FUN_10001b80(void)

{
  (**(code **)(*DAT_100bed40 + 0x80))(DAT_100bed40,0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004550 thunk_FUN_10001bb0
 * Signature and identifiers may be inferred. Body: 10004550-10004554
 * Decompiler message: 
 */

void thunk_FUN_10001bb0(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 auStack_68 [4];
  undefined4 auStack_64 [20];
  undefined4 uStack_14;
  
  if (DAT_100bed54 != 0) {
    puVar3 = auStack_64;
    for (iVar2 = 0x19; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    uStack_14 = 0;
    auStack_64[0] = 100;
    iVar2 = (**(code **)(*DAT_100bed44 + 0x60))(DAT_100bed44);
    if (iVar2 == -0x7789fe3e) {
      (**(code **)(*DAT_100bed44 + 0x6c))(DAT_100bed44);
    }
    if ((300 < DAT_10025cc0) &&
       (iVar2 = (**(code **)(*DAT_100bed44 + 0x14))
                          (DAT_100bed44,&stack0xffffff88,0,0,0x3000000,auStack_68), iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_ZBuffer_Clear_failed___s__1001cad0,pcVar1);
    }
    if (DAT_10025d10 == 0) {
      iVar2 = (**(code **)(*DAT_100bed3c + 0x60))(DAT_100bed3c);
      if (iVar2 == -0x7789fe3e) {
        (**(code **)(*DAT_100bed3c + 0x6c))(DAT_100bed3c);
      }
      iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      while (iVar2 == -0x7789fde4) {
        iVar2 = (**(code **)(*DAT_100bed3c + 0x2c))(DAT_100bed3c,0,8);
      }
    }
    else if ((300 < DAT_10025ca0 - DAT_10025c98) &&
            (iVar2 = (**(code **)(*DAT_100bed3c + 0x14))
                               (DAT_100bed3c,&DAT_10025c88,DAT_100bed40,&DAT_10025c98,0x1000000,0),
            iVar2 != 0)) {
      puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar1 = thunk_FUN_10003470(iVar2);
      (*(code *)*puVar3)(s_Windowed_Mode_Blit_failed___s__1001caa8,pcVar1);
      return;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004570 FUN_10004570
 * Signature and identifiers may be inferred. Body: 10004570-10004575
 * Decompiler message: 
 */

undefined4 FUN_10004570(void)

{
  return DAT_10025cc0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004590 FUN_10004590
 * Signature and identifiers may be inferred. Body: 10004590-10004595
 * Decompiler message: 
 */

undefined4 FUN_10004590(void)

{
  return DAT_10025cc8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100045b0 FUN_100045b0
 * Signature and identifiers may be inferred. Body: 100045b0-100045b5
 * Decompiler message: 
 */

undefined4 FUN_100045b0(void)

{
  return DAT_10025cc4;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100045d0 FUN_100045d0
 * Signature and identifiers may be inferred. Body: 100045d0-100045d5
 * Decompiler message: 
 */

undefined4 FUN_100045d0(void)

{
  return DAT_10025ccc;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100045f0 FUN_100045f0
 * Signature and identifiers may be inferred. Body: 100045f0-100045f5
 * Decompiler message: 
 */

undefined4 FUN_100045f0(void)

{
  return DAT_10025d1c;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004610 FUN_10004610
 * Signature and identifiers may be inferred. Body: 10004610-10004656
 * Decompiler message: 
 */

void __cdecl
FUN_10004610(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
            undefined4 *param_5,undefined4 *param_6)

{
  *param_1 = DAT_10025cdc;
  *param_3 = DAT_10025ce0;
  *param_5 = DAT_10025ce4;
  *param_2 = DAT_10025cd0;
  *param_4 = DAT_10025cd4;
  *param_6 = DAT_10025cd8;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004680 FUN_10004680
 * Signature and identifiers may be inferred. Body: 10004680-10004688
 * Decompiler message: 
 */

void FUN_10004680(void)

{
  thunk_FUN_100015a0(0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100046a0 FUN_100046a0
 * Signature and identifiers may be inferred. Body: 100046a0-1000470b
 * Decompiler message: 
 */

void __cdecl
FUN_100046a0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,int *param_4,
            undefined4 *param_5,undefined4 *param_6,int param_7,int param_8)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_7 * 0x50 + param_8 * 0x2fc4;
  *param_1 = *(undefined4 *)(&DAT_10025ecc + iVar1);
  *param_2 = *(undefined4 *)(&DAT_10025ed4 + iVar1);
  *param_3 = *(undefined4 *)(&DAT_10025ed8 + iVar1);
  *param_5 = *(undefined4 *)(&DAT_10025f14 + iVar1);
  iVar2 = thunk_FUN_10003390(param_8);
  *param_4 = iVar2;
  *param_6 = *(undefined4 *)(&DAT_10025f18 + iVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004730 FUN_10004730
 * Signature and identifiers may be inferred. Body: 10004730-10004735
 * Decompiler message: 
 */

undefined4 FUN_10004730(void)

{
  return DAT_10025cb8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004750 FUN_10004750
 * Signature and identifiers may be inferred. Body: 10004750-10004768
 * Decompiler message: 
 */

undefined * __cdecl FUN_10004750(int param_1)

{
  return &DAT_10025e40 + param_1 * 0x2fc4;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004780 FUN_10004780
 * Signature and identifiers may be inferred. Body: 10004780-10004798
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004780(int param_1)

{
  return (&DAT_10025ec0)[param_1 * 0xbf1];
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100047b0 FUN_100047b0
 * Signature and identifiers may be inferred. Body: 100047b0-100047f0
 * Decompiler message: 
 */

void __cdecl FUN_100047b0(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = *(undefined4 *)(&DAT_10028db0 + param_1 * 0x2fc4);
  }
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = *(undefined4 *)(&DAT_10028dac + param_1 * 0x2fc4);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004820 FUN_10004820
 * Signature and identifiers may be inferred. Body: 10004820-10004837
 * Decompiler message: 
 */

void __cdecl FUN_10004820(undefined4 param_1,uint param_2)

{
  thunk_FUN_10001e70(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004850 FUN_10004850
 * Signature and identifiers may be inferred. Body: 10004850-1000488d
 * Decompiler message: 
 */

void __cdecl FUN_10004850(LPCSTR param_1,undefined4 param_2,byte *param_3)

{
  undefined1 local_800 [2048];
  
  FUN_10007255(local_800,param_3,(undefined4 *)&stack0x00000010);
  thunk_FUN_10001fa0(param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100048a0 thunk_FUN_10004ea0
 * Signature and identifiers may be inferred. Body: 100048a0-100048a4
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10004ea0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  _DAT_10022cac = 0;
  _DAT_10022ca8 = 0;
  iVar2 = (**(code **)(*DAT_100bed48 + 0x24))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_BeginScene_error___s_1001e4d0,pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100048c0 thunk_FUN_10004ef0
 * Signature and identifiers may be inferred. Body: 100048c0-100048c4
 * Decompiler message: 
 */

void thunk_FUN_10004ef0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  iVar2 = (**(code **)(*DAT_100bed48 + 0x28))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_EndScene_error___s_1001e4f0,pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100048e0 FUN_100048e0
 * Signature and identifiers may be inferred. Body: 100048e0-100048f2
 * Decompiler message: 
 */

void __cdecl FUN_100048e0(float param_1,int param_2)

{
  thunk_FUN_100051f0(param_1,param_2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004910 FUN_10004910
 * Signature and identifiers may be inferred. Body: 10004910-10004928
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004910(int param_1)

{
  return *(undefined4 *)(&DAT_10028dd0 + param_1 * 0x2fc4);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004940 FUN_10004940
 * Signature and identifiers may be inferred. Body: 10004940-1000497e
 * Decompiler message: 
 */

void FUN_10004940(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *(undefined4 *)(&DAT_10028ddc + DAT_10025cbc * 0x2fc4);
  *param_2 = *(undefined4 *)(&DAT_10028de0 + DAT_10025cbc * 0x2fc4);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004990 FUN_10004990
 * Signature and identifiers may be inferred. Body: 10004990-10004990
 * Decompiler message: 
 */

void FUN_10004990(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100049b0 FUN_100049b0
 * Signature and identifiers may be inferred. Body: 100049b0-100049b0
 * Decompiler message: 
 */

void FUN_100049b0(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100049d0 FUN_100049d0
 * Signature and identifiers may be inferred. Body: 100049d0-100049d0
 * Decompiler message: 
 */

void FUN_100049d0(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100049f0 FUN_100049f0
 * Signature and identifiers may be inferred. Body: 100049f0-100049f0
 * Decompiler message: 
 */

void FUN_100049f0(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004a10 FUN_10004a10
 * Signature and identifiers may be inferred. Body: 10004a10-10004aa6
 * Decompiler message: 
 */

undefined * FUN_10004a10(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  DAT_100de130 = param_1;
  if (param_1 == (undefined4 *)0x0) {
    return (undefined *)0x0;
  }
  puVar2 = &DAT_100de118;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_1;
    param_1 = param_1 + 1;
    puVar2 = puVar2 + 1;
  }
  DAT_100de130 = &DAT_100de118;
  if (DAT_100de120 == (code *)0x0) {
    DAT_100de120 = thunk_FUN_10004990;
  }
  if (DAT_100de124 == (code *)0x0) {
    DAT_100de124 = thunk_FUN_100049b0;
  }
  if (DAT_100de128 == (code *)0x0) {
    DAT_100de128 = thunk_FUN_100049d0;
  }
  if (DAT_100de12c == (code *)0x0) {
    DAT_100de12c = thunk_FUN_100049f0;
  }
  if (DAT_100de118 != 0x18) {
    (*DAT_100de124)(s_Invalid_structure_size__rimport__1001e414);
  }
  return &DAT_1001e2b0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004ae0 gap_routine_10004ae0
 * Signature and identifiers may be inferred. Body: 10004ae0-10004b03
 * Decompiler message: 
 */

void gap_routine_10004ae0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if (DAT_100de130 != 0) {
    (**(code **)(DAT_100de130 + 0xc))
              (s__s__i___assertion_failed____s___1001e440,param_2,param_3,param_1);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004b20 FUN_10004b20
 * Signature and identifiers may be inferred. Body: 10004b20-10004d2e
 * Decompiler message: 
 */

undefined4 FUN_10004b20(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piStack_b4;
  int iStack_a0;
  int local_9c [4];
  int aiStack_8c [18];
  undefined4 auStack_44 [8];
  uint uStack_24;
  
  piStack_b4 = local_9c;
  puVar3 = &DAT_100de144;
  for (iVar2 = 0x12; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0xffffffff;
    puVar3 = puVar3 + 1;
  }
  puVar3 = &DAT_10031d30;
  for (iVar2 = 0x23400; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  piVar4 = local_9c;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  DAT_100de178 = 0;
  DAT_100de17c = 0;
  DAT_100de170 = 0;
  DAT_100de174 = 0;
  DAT_100de15c = 0;
  (**(code **)(*DAT_100bed38 + 0x28))(DAT_100bed38,&DAT_10025ca8,thunk_FUN_100033e0);
  if (iStack_a0 == 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_rdx6__No_DepthBuffer__1001e4b4);
  }
  DAT_10025e10 = (uint)(local_9c[0] != 0);
  DAT_10025d1c = iStack_a0 - local_9c[0];
  piVar4 = aiStack_8c;
  for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  aiStack_8c[0] = 0x7c;
  aiStack_8c[1] = 0x1007;
  uStack_24 = DAT_10025e0c | 0x20000;
  puVar3 = (undefined4 *)&stack0xffffff54;
  puVar5 = auStack_44;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  aiStack_8c[3] = DAT_10025cc0;
  aiStack_8c[2] = DAT_10025cc8;
  thunk_FUN_10002150(&PTR_caseD_8876081c_10004000,&stack0xffffff50,&piStack_b4);
  if (*(int *)(&DAT_10028dc0 + DAT_10025cbc * 0x2fc4) != 0) {
    piStack_b4 = (int *)((int)piStack_b4 - *(int *)(&DAT_10028dbc + DAT_10025cbc * 0x2fc4));
  }
  if (piStack_b4 < (int *)(DAT_10025cc8 * DAT_10025cc0 * 2)) {
    return 0;
  }
  iVar2 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,aiStack_8c,&DAT_100bed44,0);
  if (iVar2 == -0x7789fe84) {
    return 0;
  }
  if (iVar2 < 0) {
    puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar1 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar3)(s_ZBuffer_Creation_error___s_1001e494,pcVar1);
  }
  (**(code **)(*DAT_100bed40 + 0xc))(DAT_100bed40,DAT_100bed44);
  iVar2 = (**(code **)(*DAT_100bed38 + 0x20))
                    (DAT_100bed38,&DAT_10025ca8,DAT_100bed40,&DAT_100bed48,0);
  if (iVar2 < 0) {
    puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar1 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar3)(s_Create3DDevice_Error___s_1001e474,pcVar1);
  }
  thunk_FUN_10005d50();
  thunk_FUN_10003190();
  thunk_FUN_10004dc0();
  thunk_FUN_100054f0();
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004dc0 FUN_10004dc0
 * Signature and identifiers may be inferred. Body: 10004dc0-10004e6e
 * Decompiler message: 
 */

void FUN_10004dc0(void)

{
  int iVar1;
  int **ppiVar2;
  int *piStack_44;
  int *apiStack_40 [4];
  
  apiStack_40[3] = (int *)0x0;
  apiStack_40[2] = (int *)&DAT_100bed4c;
  apiStack_40[1] = DAT_100bed38;
  apiStack_40[0] = (int *)0x10004dd6;
  (**(code **)(*DAT_100bed38 + 0x18))();
  apiStack_40[0] = DAT_100bed4c;
  piStack_44 = DAT_100bed48;
  ppiVar2 = &piStack_44;
  (**(code **)(*DAT_100bed48 + 0x14))();
  for (iVar1 = 0xb; ppiVar2 = ppiVar2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *ppiVar2 = (int *)0x0;
  }
  apiStack_40[1] = (int *)0x0;
  apiStack_40[2] = (int *)0x0;
  apiStack_40[3] = (int *)DAT_10025cc0;
  apiStack_40[0] = (int *)0x2c;
  (**(code **)(*DAT_100bed4c + 0x44))(DAT_100bed4c,apiStack_40);
  (**(code **)(*DAT_100bed48 + 0x30))(DAT_100bed48,DAT_100bed4c);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004ea0 FUN_10004ea0
 * Signature and identifiers may be inferred. Body: 10004ea0-10004ed9
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10004ea0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  _DAT_10022cac = 0;
  _DAT_10022ca8 = 0;
  iVar2 = (**(code **)(*DAT_100bed48 + 0x24))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_BeginScene_error___s_1001e4d0,pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004ef0 FUN_10004ef0
 * Signature and identifiers may be inferred. Body: 10004ef0-10004f1b
 * Decompiler message: 
 */

void FUN_10004ef0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  iVar2 = (**(code **)(*DAT_100bed48 + 0x28))(DAT_100bed48);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(s_d3d_EndScene_error___s_1001e4f0,pcVar3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10004f30 FUN_10004f30
 * Signature and identifiers may be inferred. Body: 10004f30-10005151
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10004f30(int param_1,int param_2)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  uint *puVar7;
  uint *puVar8;
  int local_c;
  
  if (DAT_100de168 == 0) {
    if (0 < param_2) {
      puVar8 = &DAT_100de194;
      puVar7 = (uint *)(param_1 + 0x18);
      local_c = param_2;
      do {
        puVar8[-1] = puVar7[-6];
        *puVar8 = puVar7[-5];
        fVar2 = (float)puVar7[-3] * 16.0 + _DAT_100de140;
        puVar8[1] = (uint)fVar2;
        puVar8[2] = (uint)fVar2;
        *(uint *)(((int)&DAT_100de190 - param_1) + (int)puVar7) = puVar7[-2];
        *(uint *)(((int)&DAT_100de194 - param_1) + (int)puVar7) = puVar7[-1];
        puVar8[3] = *puVar7;
        fVar2 = (float)puVar7[-4];
        if ((DAT_100de160 == 0) || (fVar2 < _DAT_100de994)) {
          iVar5 = 0xff;
        }
        else if (fVar2 <= _DAT_1001e468) {
          DAT_100deeb8 = (int)ROUND((fVar2 - _DAT_100de994) * _DAT_100de990);
          iVar5 = 0xff - DAT_100deeb8;
        }
        else {
          iVar5 = 0;
        }
        if (DAT_100de158 == 1) {
          fVar2 = (float)(*puVar7 >> 0x18) * 0.003921569;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar7 >> 0x10 & 0xff) * fVar2 - _DAT_1001e530);
          uVar3 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar7 >> 8 & 0xff) * fVar2 - _DAT_1001e530);
          uVar4 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar7 & 0xff) * fVar2 - _DAT_1001e530);
          puVar8[3] = ((uVar3 & 0xff | 0xffffff00) << 8 | uVar4 & 0xff) << 8 | _DAT_100deec8 & 0xff;
        }
        else {
          puVar8[4] = iVar5 << 0x18;
        }
        puVar8 = puVar8 + 8;
        puVar7 = puVar7 + 8;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
    DAT_100de174 = DAT_100de174 + -1 + param_2;
    iVar5 = (**(code **)(*DAT_100bed48 + 0x70))
                      (DAT_100bed48,3,0x1c4,&DAT_100de190,param_2,-(DAT_100de15c != 0) & 4U | 0x18);
    if (iVar5 != 0) {
      puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar6 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar1)(s_d3d_DrawLineStrip_error___s_1001e50c,pcVar6);
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100051f0 FUN_100051f0
 * Signature and identifiers may be inferred. Body: 100051f0-1000544b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_100051f0(float param_1,int param_2)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  uint *puVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 local_14;
  int local_10;
  
  if (DAT_100de168 == 0) {
    if (param_2 < 0) {
      param_2 = -param_2;
      local_14 = 5;
    }
    else {
      local_14 = 6;
    }
    if (0 < param_2) {
      puVar7 = &DAT_100de194;
      iVar10 = (int)&DAT_100de190 - (int)param_1;
      puVar6 = (uint *)((int)param_1 + 0x18);
      iVar8 = (int)&DAT_100de194 - (int)param_1;
      local_10 = param_2;
      do {
        puVar7[-1] = puVar6[-6];
        *puVar7 = puVar6[-5];
        fVar2 = (float)puVar6[-3] * 16.0 + _DAT_100de140;
        puVar7[1] = (uint)fVar2;
        puVar7[2] = (uint)fVar2;
        *(uint *)(iVar10 + (int)puVar6) = puVar6[-2];
        *(uint *)(iVar8 + (int)puVar6) = puVar6[-1];
        fVar2 = (float)puVar6[-4];
        if ((DAT_100de160 == 0) || (fVar2 < _DAT_100de994)) {
          iVar9 = 0xff;
        }
        else if (fVar2 <= _DAT_1001e468) {
          DAT_100deeb8 = (int)ROUND((fVar2 - _DAT_100de994) * _DAT_100de990);
          iVar9 = 0xff - DAT_100deeb8;
        }
        else {
          iVar9 = 0;
        }
        uVar3 = *puVar6;
        if (DAT_100de158 == 1) {
          param_1 = (float)(uVar3 >> 0x18) * 0.003921569;
          if (iVar9 < 0x40) {
            param_1 = (float)iVar9 * 0.015625 * param_1;
          }
          _DAT_100deec8 = (uint)ROUND((float)(uVar3 >> 0x10 & 0xff) * param_1 - _DAT_1001e530);
          uVar3 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar6 >> 8 & 0xff) * param_1 - _DAT_1001e530);
          uVar4 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar6 & 0xff) * param_1 - _DAT_1001e530);
          puVar7[3] = ((uVar3 & 0xff | 0xffffff00) << 8 | uVar4 & 0xff) << 8 | _DAT_100deec8 & 0xff;
        }
        else {
          puVar7[3] = uVar3;
          puVar7[4] = iVar9 << 0x18;
        }
        puVar7 = puVar7 + 8;
        puVar6 = puVar6 + 8;
        local_10 = local_10 + -1;
      } while (local_10 != 0);
    }
    DAT_100de170 = DAT_100de170 + -2 + param_2;
    iVar8 = (**(code **)(*DAT_100bed48 + 0x70))
                      (DAT_100bed48,local_14,0x1c4,&DAT_100de190,param_2,
                       -(DAT_100de15c != 0) & 4U | 0x18);
    if (iVar8 != 0) {
      puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar5 = thunk_FUN_10003470(iVar8);
      (*(code *)*puVar1)(s__d3d_DrawPrim_Strip_Fan_error____1001e533 + 1,pcVar5);
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100054f0 FUN_100054f0
 * Signature and identifiers may be inferred. Body: 100054f0-1000562d
 * Decompiler message: 
 */

void FUN_100054f0(void)

{
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,6,0);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,4,4);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,5,2);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x10,2);
  (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x11,2);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1a,1);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1d,0);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,7,1);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,0);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x10,0);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x18,8);
  if (DAT_10025e10 != 0) {
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x39,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x3a,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x38,5);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x35,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x36,1);
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x37,3);
  }
  (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,0);
  DAT_100de168 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005680 FUN_10005680
 * Signature and identifiers may be inferred. Body: 10005680-100056ed
 * Decompiler message: 
 */

void __cdecl FUN_10005680(undefined4 param_1)

{
  int iVar1;
  
  if (*(int *)(&DAT_10028dd4 + DAT_10025cbc * 0x2fc4) != 0) {
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x29,param_1);
    return;
  }
  iVar1 = 8;
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x18,8);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x19,(-(uint)(iVar1 != 0) & 0xfffffffc) + 8);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xf,iVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005710 gap_routine_10005710
 * Signature and identifiers may be inferred. Body: 10005710-10005743
 * Decompiler message: 
 */

void gap_routine_10005710(void)

{
  undefined4 uVar1;
  
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x18,0x80);
  uVar1 = 0x19;
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x19,5);
  (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xf,uVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005760 FUN_10005760
 * Signature and identifiers may be inferred. Body: 10005760-10005b40
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10005760(int param_1,uint param_2)

{
  int iVar1;
  
  if ((&DAT_100de144)[param_1] == param_2) {
    return;
  }
  (&DAT_100de144)[param_1] = param_2;
  switch(param_1) {
  case 0:
    iVar1 = 2 - (uint)(param_2 != 0);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x10,iVar1);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x11,iVar1);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 1:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xe,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 2:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x17,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 3:
    DAT_100de178 = DAT_100de178 + 1;
    if ((DAT_100de18c == 0) && (param_2 != 0)) {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,(&DAT_10031d34)[param_2 * 0x8d]);
      if (*(int *)(&DAT_10031d40 + param_2 * 0x234) == 1) {
        thunk_FUN_10005680(1);
        DAT_100de17c = DAT_100de17c + 1;
        return;
      }
    }
    else {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,0);
    }
    thunk_FUN_10005680(0);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 4:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x16,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 5:
    switch(param_2) {
    case 0:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,0);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,1);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,1);
      }
      thunk_FUN_10005760(8,0);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    case 1:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,2);
      break;
    case 2:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,5);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,6);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,1);
      }
      thunk_FUN_10005760(8,1);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    case 3:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,3);
      break;
    default:
      goto switchD_1000578b_caseD_6;
    }
    if (DAT_100de160 != 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,0);
    }
    thunk_FUN_10005760(8,2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 7:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,param_2 != 0 && DAT_100de158 != 1);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 8:
    if (DAT_10025d2c != 0) {
      DAT_100de17c = DAT_100de17c + 1;
      _DAT_100de140 = (float)((float10)param_2 * (float10)1.9073486328125e-06 * (float10)16.0);
      return;
    }
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x2f,param_2);
    _DAT_100de140 = 0.0;
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,8,param_2 >> 1);
    DAT_100de18c = param_2 & 1;
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 0xf:
    if (DAT_10025e10 != 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x34,param_2);
      (**(code **)(*DAT_100bed48 + 0x58))
                (DAT_100bed48,0x38,(-(uint)(param_2 != 0) & 0xfffffffd) + 8);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    }
    break;
  case 0x10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,3,(-(param_2 != 0) & 2U) + 1);
  }
switchD_1000578b_caseD_6:
  DAT_100de17c = DAT_100de17c + 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005cb0 FUN_10005cb0
 * Signature and identifiers may be inferred. Body: 10005cb0-10005cd7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10005cb0(float param_1,float param_2)

{
  _DAT_100de994 = param_1;
  _DAT_1001e468 = param_2;
  _DAT_100de990 = 255.0 / (param_2 - param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005cf0 FUN_10005cf0
 * Signature and identifiers may be inferred. Body: 10005cf0-10005d12
 * Decompiler message: 
 */

void __cdecl FUN_10005cf0(int param_1)

{
  if (DAT_1001e46c != param_1) {
    DAT_1001e46c = param_1;
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x22,param_1);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005d30 FUN_10005d30
 * Signature and identifiers may be inferred. Body: 10005d30-10005d3b
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10005d30(int param_1)

{
  return (&DAT_100de144)[param_1];
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005d50 FUN_10005d50
 * Signature and identifiers may be inferred. Body: 10005d50-10005ed1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10005d50(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  uint *puVar8;
  int local_64 [24];
  int local_4;
  
  local_64[10] = 1;
  local_64[0xb] = 1;
  local_64[0xc] = 2;
  local_64[0xd] = 2;
  local_64[7] = 0;
  local_64[8] = 0;
  local_64[9] = 0;
  local_64[0] = 0x20;
  local_64[1] = 0x10;
  local_64[2] = 8;
  local_64[3] = 0x20;
  local_64[4] = 0x10;
  local_64[5] = 0x20;
  local_64[6] = 0x10;
  uVar3 = 0;
  do {
    iVar2 = *(int *)((int)local_64 + uVar3 + 0x1c);
    piVar5 = local_64 + 0xe;
    for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
      *piVar5 = 0;
      piVar5 = piVar5 + 1;
    }
    local_64[0xf] = *(undefined4 *)((int)local_64 + uVar3);
    local_4 = 0;
    local_64[0xe] = iVar2;
    (**(code **)(*DAT_100bed48 + 0x20))(DAT_100bed48,explicit_callback_body_10005f50,local_64 + 0xe)
    ;
    if (local_4 != 0) {
      piVar5 = local_64 + 0x10;
      piVar6 = &DAT_10025d34 + iVar2 * 8;
      for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
        *piVar6 = *piVar5;
        piVar5 = piVar5 + 1;
        piVar6 = piVar6 + 1;
      }
      (&DAT_10025d94)[iVar2] = 1;
      (&DAT_10025d38)[iVar2 * 8] = (&DAT_10025d38)[iVar2 * 8] & 0xfff18163;
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0x1c);
  if ((DAT_10025d94 == 0) || (DAT_10025d9c == 0)) {
    (**(code **)(DAT_100de130 + 0xc))(s_Couldn_t_find_all_needed_texture_1001e55c);
  }
  if (DAT_10025d98 == 0) {
    _DAT_10025d28 = 1;
    DAT_10025d98 = 1;
    puVar4 = &DAT_10025d34;
    puVar7 = &DAT_10025d54;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar7 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar7 = puVar7 + 1;
    }
  }
  puVar8 = &DAT_10025d44;
  piVar5 = (int *)&DAT_10025db4;
  do {
    piVar5[-5] = puVar8[-1];
    thunk_FUN_10003320(*puVar8,piVar5 + -4,piVar5);
    thunk_FUN_10003320(puVar8[1],piVar5 + -3,piVar5 + 1);
    thunk_FUN_10003320(puVar8[2],piVar5 + -2,piVar5 + 2);
    thunk_FUN_10003320(puVar8[3],piVar5 + -1,piVar5 + 3);
    piVar5 = piVar5 + 9;
    puVar8 = puVar8 + 8;
  } while (piVar5 < &DAT_10025e20);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10005f50 explicit_callback_body_10005f50
 * Signature and identifiers may be inferred. Body: 10005f50-10006057
 * Decompiler message: 
 */

undefined4 explicit_callback_body_10005f50(int *param_1,int *param_2)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  piVar2 = param_2;
  piVar4 = param_1;
  uVar1 = param_1[1];
  if ((uVar1 & 0xe7e9c) != 0) {
    return 1;
  }
  if (param_2[1] != param_1[3]) {
    return 1;
  }
  if ((param_2[1] == 8) && ((uVar1 & 0x20) == 0)) {
    return 1;
  }
  if (*param_2 == 0) {
    if ((uVar1 & 3) == 0) {
      param_2[10] = 1;
      piVar4 = param_2 + 2;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *piVar4 = *param_1;
        param_1 = param_1 + 1;
        piVar4 = piVar4 + 1;
      }
      return 1;
    }
    return 1;
  }
  if ((uVar1 & 2) == 0) {
    if ((uVar1 & 1) == 0) {
      return 1;
    }
    thunk_FUN_10003320(param_1[4],(int *)&param_2,(int *)&param_1);
    if (piVar4[3] == 0x10) {
      if ((*piVar2 == 1) && (param_1 == (int *)0x4)) {
        return 1;
      }
      if ((*piVar2 == 2) && (param_1 != (int *)0x4)) {
        return 1;
      }
    }
    piVar5 = piVar2 + 2;
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar5 = *piVar4;
      piVar4 = piVar4 + 1;
      piVar5 = piVar5 + 1;
    }
    piVar2[10] = 1;
    return 0;
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100060b0 FUN_100060b0
 * Signature and identifiers may be inferred. Body: 100060b0-1000616e
 * Decompiler message: 
 */

int __cdecl FUN_100060b0(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  void *pvVar2;
  int iVar3;
  
  iVar3 = 1;
  piVar1 = &DAT_10031f78;
  do {
    if (*piVar1 == 0) {
      if (param_4 != 0) {
        pvVar2 = _malloc(param_1 * param_2);
        *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
        pvVar2 = _malloc(0x400);
        *(void **)(&DAT_10031d3c + iVar3 * 0x234) = pvVar2;
        (&DAT_10031d44)[iVar3 * 0x8d] = 1;
        return iVar3;
      }
      pvVar2 = _malloc(param_1 * param_2 * 4);
      *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
      *(undefined4 *)(&DAT_10031d3c + iVar3 * 0x234) = 0;
      (&DAT_10031d44)[iVar3 * 0x8d] = 1;
      return iVar3;
    }
    piVar1 = piVar1 + 0x8d;
    iVar3 = iVar3 + 1;
  } while (piVar1 < &DAT_100bed44);
  (**(code **)(DAT_100de130 + 0xc))(s_rdx6__Internal_Error__Texture_ta_1001e590);
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100061a0 FUN_100061a0
 * Signature and identifiers may be inferred. Body: 100061a0-1000624e
 * Decompiler message: 
 */

void __cdecl FUN_100061a0(int param_1)

{
  int *piVar1;
  code *pcVar2;
  
  if ((&DAT_10031d44)[param_1 * 0x8d] == 0) {
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  if (*(undefined **)(&DAT_10031d38 + param_1 * 0x234) != (undefined *)0x0) {
    FUN_100073e0(*(undefined **)(&DAT_10031d38 + param_1 * 0x234));
  }
  if (*(undefined **)(&DAT_10031d3c + param_1 * 0x234) != (undefined *)0x0) {
    FUN_100073e0(*(undefined **)(&DAT_10031d3c + param_1 * 0x234));
  }
  piVar1 = (int *)(&DAT_10031d30)[param_1 * 0x8d];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    (&DAT_10031d30)[param_1 * 0x8d] = 0;
  }
  piVar1 = (int *)(&DAT_10031d34)[param_1 * 0x8d];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    (&DAT_10031d34)[param_1 * 0x8d] = 0;
  }
  if ((undefined *)(&DAT_10031f58)[param_1 * 0x8d] != (undefined *)0x0) {
    FUN_100073e0((undefined *)(&DAT_10031f58)[param_1 * 0x8d]);
    (&DAT_10031f58)[param_1 * 0x8d] = 0;
  }
  if ((undefined *)(&DAT_10031f5c)[param_1 * 0x8d] != (undefined *)0x0) {
    FUN_100073e0((undefined *)(&DAT_10031f5c)[param_1 * 0x8d]);
    (&DAT_10031f5c)[param_1 * 0x8d] = 0;
  }
  (&DAT_10031d44)[param_1 * 0x8d] = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10006280 FUN_10006280
 * Signature and identifiers may be inferred. Body: 10006280-100063d2
 * Decompiler message: 
 */

void FUN_10006280(void)

{
  int iVar1;
  uint unaff_EBX;
  int iVar2;
  uint unaff_EBP;
  uint unaff_ESI;
  int *piVar3;
  uint unaff_EDI;
  uint uVar4;
  int *piStack_30;
  undefined4 *puStack_2c;
  undefined4 *puStack_28;
  undefined4 *puStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  puStack_24 = &local_1c;
  local_c = 0;
  puStack_28 = &local_14;
  local_8 = 0;
  local_4 = 0;
  puStack_2c = &local_10;
  local_10 = 0x1000;
  piStack_30 = DAT_100bed34;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x5c))();
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_GetAvailableVidMem_failed_1001e60c);
  }
  iVar1 = local_c;
  uVar4 = 0;
  iVar2 = 0;
  piVar3 = &DAT_10031f60;
  do {
    if ((piVar3[-0x87] != 0) && ((*piVar3 == 0 || (iVar1 != 0)))) {
      if (piVar3[-2] != 0) {
        if (piVar3[-1] == 0) {
          uVar4 = uVar4 + piVar3[-0x86] * piVar3[-0x85] * 4;
        }
        else {
          uVar4 = uVar4 + 0x400 + piVar3[-0x86] * piVar3[-0x85];
        }
      }
      thunk_FUN_100061a0(iVar2);
    }
    piVar3 = piVar3 + 0x8d;
    iVar2 = iVar2 + 1;
  } while (piVar3 < &DAT_100bef60);
  local_1c = 0;
  uStack_18 = 0;
  local_14 = 0;
  uStack_20 = 0x1000;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x5c))(DAT_100bed34,&uStack_20,&puStack_28,&piStack_30);
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_GetAvailableVidMem_failed_1001e60c);
  }
  (**(code **)(DAT_100de130 + 8))
            (s_rdx6___dk__dk__>__dk__dk___dk_us_1001e5c8,unaff_ESI >> 10,unaff_EBX >> 10,
             unaff_EDI >> 10,unaff_EBP >> 10,unaff_EDI - unaff_ESI >> 10,uVar4 >> 10);
  (**(code **)(*DAT_100bed38 + 0x2c))(DAT_100bed38);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10006440 FUN_10006440
 * Signature and identifiers may be inferred. Body: 10006440-1000648a
 * Decompiler message: 
 */

undefined4 * __cdecl FUN_10006440(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  if (param_1 == (undefined4 *)0x0) {
    return (undefined4 *)0x0;
  }
  puVar1 = _malloc(param_2);
  if (puVar1 == (undefined4 *)0x0) {
    (**(code **)(DAT_100de130 + 0xc))(s_CreateLocalCopy____Failed_to_all_1001e62c,param_2);
  }
  puVar3 = puVar1;
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)puVar3 = *(undefined1 *)param_1;
    param_1 = (undefined4 *)((int)param_1 + 1);
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  return puVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100064b0 FUN_100064b0
 * Signature and identifiers may be inferred. Body: 100064b0-100064ca
 * Decompiler message: 
 */

void __cdecl FUN_100064b0(int param_1,undefined4 param_2)

{
  (&DAT_10031f60)[param_1 * 0x8d] = param_2;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100064e0 FUN_100064e0
 * Signature and identifiers may be inferred. Body: 100064e0-100065a3
 * Decompiler message: 
 */

int __cdecl
FUN_100064e0(int param_1,int param_2,undefined4 *param_3,undefined4 *param_4,undefined4 param_5,
            int param_6)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = thunk_FUN_100060b0(param_1,param_2,param_3,0);
  (&DAT_10031d50)[iVar1 * 0x8d] = param_6;
  (&DAT_10031d48)[iVar1 * 0x8d] = param_1;
  (&DAT_10031d4c)[iVar1 * 0x8d] = param_2;
  *(undefined4 *)(&DAT_10031d40 + iVar1 * 0x234) = param_5;
  (&DAT_10031f60)[iVar1 * 0x8d] = 0;
  if (param_6 == 0) {
    puVar2 = thunk_FUN_10006440(param_3,((-(uint)(param_4 != (undefined4 *)0x0) & 0xfffffffd) + 4) *
                                        param_1 * param_2);
    (&DAT_10031f58)[iVar1 * 0x8d] = puVar2;
    puVar2 = thunk_FUN_10006440(param_4,0x400);
    (&DAT_10031f5c)[iVar1 * 0x8d] = puVar2;
  }
  else {
    (&DAT_10031f58)[iVar1 * 0x8d] = 0;
    (&DAT_10031f5c)[iVar1 * 0x8d] = 0;
  }
  thunk_FUN_10006be0(param_3,param_4,&DAT_10031d30 + iVar1 * 0x8d);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100065f0 FUN_100065f0
 * Signature and identifiers may be inferred. Body: 100065f0-100067c3
 * Decompiler message: 
 */

void __cdecl FUN_100065f0(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int local_80;
  int local_7c [2];
  undefined4 local_74;
  undefined4 local_70;
  uint *puStack_6c;
  undefined4 local_34 [9];
  uint *puStack_10;
  int iStack_c;
  
  iVar3 = param_3 * 0x234;
  if (*(int *)(&DAT_10031d54 + iVar3) == 0) {
    thunk_FUN_10002030(local_7c,0x1007,0x1800,0);
    local_70 = (&DAT_10031d48)[param_3 * 0x8d];
    puVar4 = &DAT_10025d34 + *(int *)(&DAT_10031d40 + iVar3) * 8;
    puVar5 = local_34;
    for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    local_74 = (&DAT_10031d4c)[param_3 * 0x8d];
    piVar7 = &local_80;
    piVar8 = (int *)0x0;
    iVar1 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,local_7c);
    if (iVar1 != 0) {
      puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar1);
      (*(code *)*puVar4)(s_Temp_surface_for_proc_text_error_1001e6b0,pcVar2);
    }
    thunk_FUN_10002030((undefined4 *)&stack0xffffff74,0,0,0);
    piVar6 = (int *)0x0;
    iVar1 = (**(code **)(*piVar8 + 100))(piVar8,0,&stack0xffffff74,1);
    if (iVar1 != 0) {
      (**(code **)(DAT_100de130 + 0xc))(s_Could_not_lock_temp_surface_for_p_1001e67c);
    }
  }
  else {
    thunk_FUN_10002030(local_7c,0,0,0);
    piVar6 = (int *)(&DAT_10031d30)[param_3 * 0x8d];
    piVar7 = local_7c;
    iVar1 = (**(code **)(*piVar6 + 100))(piVar6,0,piVar7,1);
    if (iVar1 != 0) {
      puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar1);
      (*(code *)*puVar4)(s_During_direct_proc_text_updating_1001e6e0,pcVar2);
    }
  }
  puVar4 = &DAT_10031d30 + param_3 * 0x8d;
  thunk_FUN_100069b0(puStack_6c,puStack_10,iStack_c,(int)puVar4,local_80);
  if (*(int *)(&DAT_10031d54 + iVar3) != 0) {
    (**(code **)(*(int *)*puVar4 + 0x80))((int *)*puVar4,0);
    return;
  }
  (**(code **)(*piVar7 + 0x80))(piVar7,0);
  iVar3 = (**(code **)(*(int *)*puVar4 + 0x14))((int *)*puVar4,0,piVar6,0,0x1000000,0);
  if (iVar3 != 0) {
    puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar2 = thunk_FUN_10003470(iVar3);
    (*(code *)*puVar4)(s_Blit_Error___s_1001e668,pcVar2);
  }
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 8))(piVar6);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10006850 FUN_10006850
 * Signature and identifiers may be inferred. Body: 10006850-1000688d
 * Decompiler message: 
 */

void FUN_10006850(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_10031d50;
  do {
    if ((piVar1[-3] != 0) && (*piVar1 == 0)) {
      thunk_FUN_100065f0(piVar1[0x82],piVar1[0x83],iVar2);
    }
    piVar1 = piVar1 + 0x8d;
    iVar2 = iVar2 + 1;
  } while ((int)piVar1 < 0x100bed50);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100068a0 FUN_100068a0
 * Signature and identifiers may be inferred. Body: 100068a0-1000696d
 * Decompiler message: 
 */

void FUN_100068a0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  if (DAT_10025d10 == 0) {
    iVar2 = (**(code **)(*DAT_100bed34 + 0x68))(DAT_100bed34);
    if (iVar2 == -0x7789ff1f) {
      iVar2 = (**(code **)(*DAT_100bed34 + 0x50))
                        (DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),0x811);
      if (iVar2 != 0) {
        puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar3 = thunk_FUN_10003470(iVar2);
        (*(code *)*puVar1)(s_rdx6__IDirectDraw4__SetCooperati_1001e7a4,pcVar3);
      }
      iVar2 = (**(code **)(*DAT_100bed34 + 0x54))
                        (DAT_100bed34,DAT_10025cc0,DAT_10025cc8,DAT_10025ccc,0,0);
      if (iVar2 != 0) {
        puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar3 = thunk_FUN_10003470(iVar2);
        (*(code *)*puVar1)(s_rdx6__IDirectDraw4__SetDisplayMo_1001e768,pcVar3);
      }
      iVar2 = (**(code **)(*DAT_100bed34 + 100))(DAT_100bed34);
      if (iVar2 != 0) {
        puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar3 = thunk_FUN_10003470(iVar2);
        (*(code *)*puVar1)(s_rdx6__IDirectDraw4__RestoreAllSu_1001e728,pcVar3);
      }
      thunk_FUN_10006850();
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100069b0 FUN_100069b0
 * Signature and identifiers may be inferred. Body: 100069b0-10006b65
 * Decompiler message: 
 */

void __cdecl FUN_100069b0(uint *param_1,uint *param_2,int param_3,int param_4,int param_5)

{
  int *piVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  uint uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  int extraout_EDX;
  int iVar10;
  uint *puVar11;
  int iVar12;
  uint *local_10;
  uint local_c;
  uint local_8;
  
  puVar6 = param_2;
  iVar12 = 0;
  iVar4 = *(int *)(param_4 + 0x10);
  iVar5 = *(int *)(param_4 + 0x20);
  local_8 = 0;
  if (*(int *)(param_4 + 0x1c) != 0) {
    do {
      local_c = 0;
      if (*(int *)(param_4 + 0x18) != 0) {
        piVar1 = &DAT_10025d40 + iVar4 * 8;
        puVar11 = param_1;
        param_2 = param_1;
        local_10 = param_1;
        do {
          iVar10 = *piVar1;
          if ((iVar10 == 8) && (param_3 != 0)) {
            iVar10 = 0;
            *(undefined1 *)param_2 = *(undefined1 *)(iVar12 + (int)puVar6);
            param_2 = (uint *)((int)param_2 + 1);
            iVar12 = iVar12 + 1;
          }
          if (*piVar1 == 0x10) {
            uVar8 = (undefined2)((uint)iVar4 >> 0x10);
            if ((param_3 != 0) && (iVar10 = iVar5, iVar5 == 0)) {
              uVar7 = (uint)*(byte *)(iVar12 + (int)puVar6);
              uVar7 = thunk_FUN_10007070((uint)*(byte *)(param_3 + uVar7 * 4 + 2),
                                         CONCAT22(uVar8,(ushort)*(byte *)(param_3 + 1 + uVar7 * 4)),
                                         (uint)*(byte *)(param_3 + uVar7 * 4),0,iVar4);
              *(short *)puVar11 = (short)uVar7;
              puVar11 = (uint *)((int)puVar11 + 2);
              iVar12 = iVar12 + 1;
              iVar10 = extraout_EDX;
            }
            if (*piVar1 == 0x10) {
              if ((param_3 != 0) && (iVar10 = iVar5, iVar5 != 0)) {
                pbVar2 = (byte *)(iVar12 + (int)puVar6);
                iVar12 = iVar12 + 1;
                iVar10 = 0;
                *(undefined2 *)puVar11 = *(undefined2 *)(param_4 + 0x28 + (uint)*pbVar2 * 2);
                puVar11 = (uint *)((int)puVar11 + 2);
              }
              if ((*piVar1 == 0x10) && (param_3 == 0)) {
                uVar9 = (undefined2)((uint)piVar1 >> 0x10);
                uVar7 = thunk_FUN_10007070(CONCAT22(uVar9,(ushort)*(byte *)(iVar12 + 2 + (int)puVar6
                                                                           )),
                                           CONCAT22(uVar8,(ushort)*(byte *)(iVar12 + 1 + (int)puVar6
                                                                           )),
                                           CONCAT22((short)((uint)iVar10 >> 0x10),
                                                    (ushort)*(byte *)(iVar12 + (int)puVar6)),
                                           CONCAT22(uVar9,(ushort)*(byte *)(iVar12 + 3 + (int)puVar6
                                                                           )),iVar4);
                *(short *)puVar11 = (short)uVar7;
                puVar11 = (uint *)((int)puVar11 + 2);
                iVar12 = iVar12 + 4;
              }
            }
          }
          if ((*piVar1 == 0x20) && (param_3 != 0)) {
            pbVar2 = (byte *)(iVar12 + (int)puVar6);
            puVar3 = (undefined1 *)(param_3 + (uint)*pbVar2 * 4);
            iVar12 = iVar12 + 1;
            *local_10 = (uint)CONCAT21(CONCAT11(*(undefined1 *)(param_3 + 2 + (uint)*pbVar2 * 4),
                                                puVar3[1]),*puVar3);
            local_10 = local_10 + 1;
          }
          local_c = local_c + 1;
        } while (local_c < *(uint *)(param_4 + 0x18));
      }
      local_8 = local_8 + 1;
      param_1 = (uint *)((int)param_1 + param_5);
    } while (local_8 < *(uint *)(param_4 + 0x1c));
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10006be0 FUN_10006be0
 * Signature and identifiers may be inferred. Body: 10006be0-10006f73
 * Decompiler message: 
 */

void __cdecl FUN_10006be0(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char *pcVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  int extraout_ECX;
  int iVar6;
  int unaff_ESI;
  byte *pbVar7;
  int *unaff_EDI;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int *piVar10;
  int *piStack_4bc;
  char *pcStack_4b8;
  undefined4 uVar11;
  undefined4 local_47c [2];
  undefined4 local_474;
  undefined4 local_470;
  undefined4 auStack_464 [12];
  undefined4 local_434 [9];
  undefined4 uStack_410;
  undefined4 local_404;
  uint *puStack_2c;
  int iStack_28;
  int iStack_8;
  
  thunk_FUN_10002030(local_47c,0x101007,0x1000,0x14);
  local_474 = param_3[7];
  puVar9 = &DAT_10025d34 + param_3[4] * 8;
  puVar8 = local_434;
  for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar8 = *puVar9;
    puVar9 = puVar9 + 1;
    puVar8 = puVar8 + 1;
  }
  local_470 = param_3[6];
  local_404 = 0;
  iVar5 = (**(code **)(*DAT_100bed34 + 0x18))();
  if (iVar5 != 0) {
    puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
    pcStack_4b8 = (char *)0x10006c65;
    pcStack_4b8 = thunk_FUN_10003470(iVar5);
    piStack_4bc = (int *)s_Surface_creation_error___s_1001e880;
    (*(code *)*puVar9)();
  }
  if ((&DAT_10025d40)[param_3[4] * 8] == 8) {
    puVar9 = &uStack_410;
    for (iVar5 = 0x100; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar9 = 0;
      puVar9 = puVar9 + 1;
    }
    puVar9 = &uStack_410;
    iVar5 = 0x100;
    puVar1 = (undefined1 *)(iStack_8 + 1);
    do {
      *(undefined1 *)puVar9 = puVar1[1];
      (puVar1 + 4)[(int)local_434 + (0x20 - iStack_8)] = *puVar1;
      puVar1[(int)&uStack_410 + (1 - iStack_8)] = puVar1[-1];
      puVar9 = puVar9 + 1;
      iVar5 = iVar5 + -1;
      puVar1 = puVar1 + 4;
    } while (iVar5 != 0);
    pcStack_4b8 = &stack0xfffffb60;
    uVar11 = 0;
    piStack_4bc = &uStack_410;
    (**(code **)(*DAT_100bed34 + 0x14))(DAT_100bed34,0x4c);
    (**(code **)(*(int *)*param_3 + 0x7c))((int *)*param_3,uVar11);
    if (unaff_EDI != (int *)0x0) {
      pcStack_4b8 = (char *)0x10006d0e;
      (**(code **)(*unaff_EDI + 8))();
    }
  }
  piStack_4bc = (int *)*param_3;
  pcStack_4b8 = &DAT_100184a0;
  iVar5 = (**(code **)*piStack_4bc)();
  if (iVar5 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_obtain_texture_pointer_1001e85c);
  }
  if (*(int *)(&DAT_10028dd4 + DAT_10025cbc * 0x2fc4) != 0) {
    unaff_ESI = 0;
    if ((&DAT_10025d40)[param_3[4] * 8] != 8) {
      unaff_ESI = 0xffffff;
    }
    iVar5 = (**(code **)(*(int *)*param_3 + 0x74))((int *)*param_3,8,&stack0xfffffb60);
    if (iVar5 != 0) {
      (**(code **)(DAT_100de130 + 0xc))(s_Cant_set_color_key_1001e840);
    }
  }
  thunk_FUN_10002030((undefined4 *)&stack0xfffffb68,0,0,0);
  uVar11 = 1;
  piVar10 = (int *)0x0;
  iVar5 = (**(code **)(*(int *)*param_3 + 100))((int *)*param_3,0,&stack0xfffffb68,1,0);
  uVar3 = 0;
  if (iVar5 != 0) {
    pcStack_4b8 = (undefined *)0x1;
    thunk_FUN_10002030((undefined4 *)&stack0xfffffb54,0x1007,0x1800,0);
    puVar9 = &DAT_10025d34 + param_3[4] * 8;
    puVar8 = auStack_464;
    for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar9;
      puVar9 = puVar9 + 1;
      puVar8 = puVar8 + 1;
    }
    iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,&stack0xfffffb54,&piStack_4bc,0);
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar9)(s_Create_surface_error___s_1001e820,pcVar2);
    }
    thunk_FUN_10002030(&piStack_4bc,0,0,0);
    iVar5 = (**(code **)(*piVar10 + 100))(piVar10,0,&piStack_4bc,1,0);
    uVar3 = 0;
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar5);
      uVar3 = (*(code *)*puVar9)(s_Could_not_lock_temp_surface___08_1001e7f4,iVar5,pcVar2);
    }
  }
  if (((param_3[8] != 0) && (iVar5 = param_3[4] * 0x20, (&DAT_10025d40)[param_3[4] * 8] != 0)) &&
     (iStack_28 != 0)) {
    puVar9 = param_3 + 10;
    pbVar7 = (byte *)(iStack_28 + 2);
    iVar6 = 0x100;
    do {
      uVar3 = thunk_FUN_10007070(CONCAT22((short)((uint)param_3[4] >> 0x10),(ushort)*pbVar7),
                                 CONCAT22((short)((uint)iVar5 >> 0x10),(ushort)pbVar7[-1]),
                                 CONCAT22((short)(uVar3 >> 0x10),(ushort)pbVar7[-2]),0,param_3[4]);
      *(short *)puVar9 = (short)uVar3;
      puVar9 = (undefined4 *)((int)puVar9 + 2);
      pbVar7 = pbVar7 + 4;
      iVar6 = iVar6 + -1;
      iVar5 = extraout_ECX;
    } while (iVar6 != 0);
  }
  thunk_FUN_100069b0((uint *)0x0,puStack_2c,iStack_28,(int)param_3,unaff_ESI);
  pcVar2 = pcStack_4b8;
  if (pcStack_4b8 == (undefined *)0x0) {
    (**(code **)(*(int *)*param_3 + 0x80))((int *)*param_3,0);
  }
  else {
    (**(code **)(*piStack_4bc + 0x80))(piStack_4bc,0);
    piVar10 = (int *)0x0;
    iVar5 = (**(code **)(*(int *)*param_3 + 0x14))((int *)*param_3,0,uVar11,0,0x1000000);
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar4 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar9)(s_Blit___s_1001e7e4,pcVar4);
    }
    if (piVar10 != (int *)0x0) {
      (**(code **)(*piVar10 + 8))(piVar10);
    }
  }
  param_3[9] = (uint)(pcVar2 == (undefined *)0x0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007070 FUN_10007070
 * Signature and identifiers may be inferred. Body: 10007070-10007107
 * Decompiler message: 
 */

uint __cdecl
FUN_10007070(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5
            )

{
  int iVar1;
  
  if (param_5 == 1) {
    if ((((ushort)param_1 == 0) && ((ushort)param_2 == 0)) && ((ushort)param_3 == 0)) {
      param_4 = 0xff;
    }
    else {
      param_4 = 0;
    }
  }
  iVar1 = param_5 * 0x24;
  return CONCAT22((short)((uint)param_4 >> 0x10),
                  (ushort)param_4 >>
                  (8U - (char)*(undefined4 *)(&DAT_10025dc0 + param_5 * 0x24) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025db0 + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_3 >> 0x10),
                  (ushort)param_3 >> (8U - (char)*(undefined4 *)(&DAT_10025dbc + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025dac + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_2 >> 0x10),
                  (ushort)param_2 >> (8U - (char)*(undefined4 *)(&DAT_10025db8 + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025da8 + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_1 >> 0x10),
                  (ushort)param_1 >> (8U - (char)*(undefined4 *)(&DAT_10025db4 + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025da4 + iVar1) & 0x1f);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007138 USER32.DLL::SetWindowPos
 * Signature and identifiers may be inferred. Body: 10007138-1000713d
 * Decompiler message: 
 */

BOOL SetWindowPos(HWND hWnd,HWND hWndInsertAfter,int X,int Y,int cx,int cy,UINT uFlags)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10007138. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = SetWindowPos(hWnd,hWndInsertAfter,X,Y,cx,cy,uFlags);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000713e USER32.DLL::GetSystemMetrics
 * Signature and identifiers may be inferred. Body: 1000713e-10007143
 * Decompiler message: 
 */

int GetSystemMetrics(int nIndex)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1000713e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = GetSystemMetrics(nIndex);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007144 USER32.DLL::ClientToScreen
 * Signature and identifiers may be inferred. Body: 10007144-10007149
 * Decompiler message: 
 */

BOOL ClientToScreen(HWND hWnd,LPPOINT lpPoint)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10007144. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = ClientToScreen(hWnd,lpPoint);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000714a USER32.DLL::GetClientRect
 * Signature and identifiers may be inferred. Body: 1000714a-1000714f
 * Decompiler message: 
 */

BOOL GetClientRect(HWND hWnd,LPRECT lpRect)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1000714a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = GetClientRect(hWnd,lpRect);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007150 USER32.DLL::GetWindowRect
 * Signature and identifiers may be inferred. Body: 10007150-10007155
 * Decompiler message: 
 */

BOOL GetWindowRect(HWND hWnd,LPRECT lpRect)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10007150. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = GetWindowRect(hWnd,lpRect);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007156 USER32.DLL::wsprintfA
 * Signature and identifiers may be inferred. Body: 10007156-1000715b
 * Decompiler message: 
 */

int __cdecl wsprintfA(LPSTR param_1,LPCSTR param_2,...)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10007156. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = wsprintfA(param_1,param_2);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000715c GDI32.DLL::TextOutA
 * Signature and identifiers may be inferred. Body: 1000715c-10007161
 * Decompiler message: 
 */

BOOL TextOutA(HDC hdc,int x,int y,LPCSTR lpString,int c)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1000715c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = TextOutA(hdc,x,y,lpString,c);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007162 GDI32.DLL::SetTextColor
 * Signature and identifiers may be inferred. Body: 10007162-10007167
 * Decompiler message: 
 */

COLORREF SetTextColor(HDC hdc,COLORREF color)

{
  COLORREF CVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10007162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  CVar1 = SetTextColor(hdc,color);
  return CVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007168 GDI32.DLL::SetBkMode
 * Signature and identifiers may be inferred. Body: 10007168-1000716d
 * Decompiler message: 
 */

int SetBkMode(HDC hdc,int mode)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10007168. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = SetBkMode(hdc,mode);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000716e DDRAW.DLL::DirectDrawCreate
 * Signature and identifiers may be inferred. Body: 1000716e-10007173
 * Decompiler message: 
 */

void DirectDrawCreate(void)

{
                    /* WARNING: Could not recover jumptable at 0x1000716e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DirectDrawCreate();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007174 DDRAW.DLL::DirectDrawEnumerateA
 * Signature and identifiers may be inferred. Body: 10007174-10007179
 * Decompiler message: 
 */

void DirectDrawEnumerateA(void)

{
                    /* WARNING: Could not recover jumptable at 0x10007174. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DirectDrawEnumerateA();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000717a FUN_1000717a
 * Signature and identifiers may be inferred. Body: 1000717a-10007190
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000717a(void)

{
  void *extraout_ECX;
  
  FUN_10007192();
  _DAT_100deb48 = FUN_100076c2();
  FUN_10007672(extraout_ECX);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007191 crt_pointer_ret_10007191
 * Signature and identifiers may be inferred. Body: 10007191-10007191
 * Decompiler message: 
 */

void crt_pointer_ret_10007191(void)

{
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007192 FUN_10007192
 * Signature and identifiers may be inferred. Body: 10007192-100071c9
 * Decompiler message: 
 */

void FUN_10007192(void)

{
  PTR___fptrap_1001e8c0 = explicit_callback_body_10007745;
  PTR___fptrap_1001e8bc = __cfltcvt;
  PTR___fptrap_1001e8c4 = __fassign;
  PTR___fptrap_1001e8c8 = FUN_100076eb;
  PTR___fptrap_1001e8cc = explicit_callback_body_10007793;
  PTR___fptrap_1001e8d0 = __cfltcvt;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100071ca gap_routine_100071ca
 * Signature and identifiers may be inferred. Body: 100071ca-100071d9
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 gap_routine_100071ca(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = _DAT_100deb44;
  _DAT_100deb44 = param_1;
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100071dc __ftol
 * Signature and identifiers may be inferred. Body: 100071dc-10007202
 * Decompiler message: 
 */

/* Library Function - Single Match
    __ftol
   
   Library: Visual Studio */

longlong __ftol(void)

{
  float10 in_ST0;
  
  return (longlong)ROUND(in_ST0);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007203 FUN_10007203
 * Signature and identifiers may be inferred. Body: 10007203-10007254
 * Decompiler message: 
 */

int __cdecl FUN_10007203(undefined1 *param_1,byte *param_2)

{
  int iVar1;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_1c = param_1;
  local_24 = param_1;
  local_18 = 0x42;
  local_20 = 0x7fffffff;
  iVar1 = FUN_10007c29((int *)&local_24,param_2,(undefined4 *)&stack0x0000000c);
  local_20 = local_20 + -1;
  if (local_20 < 0) {
    FUN_10007b11(0,(int *)&local_24);
  }
  else {
    *local_24 = 0;
  }
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007255 FUN_10007255
 * Signature and identifiers may be inferred. Body: 10007255-100072a5
 * Decompiler message: 
 */

int __cdecl FUN_10007255(undefined1 *param_1,byte *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_1c = param_1;
  local_24 = param_1;
  local_18 = 0x42;
  local_20 = 0x7fffffff;
  iVar1 = FUN_10007c29((int *)&local_24,param_2,param_3);
  local_20 = local_20 + -1;
  if (local_20 < 0) {
    FUN_10007b11(0,(int *)&local_24);
  }
  else {
    *local_24 = 0;
  }
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100072a6 _malloc
 * Signature and identifiers may be inferred. Body: 100072a6-100072b7
 * Decompiler message: 
 */

/* Library Function - Single Match
    _malloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl _malloc(size_t _Size)

{
  void *pvVar1;
  
  pvVar1 = __nh_malloc(_Size,DAT_100deb60);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100072b8 __nh_malloc
 * Signature and identifiers may be inferred. Body: 100072b8-100072e3
 * Decompiler message: 
 */

/* Library Function - Single Match
    __nh_malloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl __nh_malloc(size_t _Size,int _NhFlag)

{
  void *pvVar1;
  int iVar2;
  
  if (_Size < 0xffffffe1) {
    do {
      pvVar1 = (void *)FUN_100072e4((uint *)_Size);
      if (pvVar1 != (void *)0x0) {
        return pvVar1;
      }
      if (_NhFlag == 0) {
        return (void *)0x0;
      }
      iVar2 = FUN_1000845d(_Size);
    } while (iVar2 != 0);
  }
  return (void *)0x0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100072e4 FUN_100072e4
 * Signature and identifiers may be inferred. Body: 100072e4-1000734a;10007354-100073a6;100073b3-100073df
 * Decompiler message: 
 */

void __cdecl FUN_100072e4(uint *param_1)

{
  int *piVar1;
  uint dwBytes;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019900;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  if (DAT_100e069c == 3) {
    ExceptionList = &local_14;
    if (param_1 <= DAT_100e0688) {
      ExceptionList = &local_14;
      FUN_10009fed(9);
      local_8 = 0;
      piVar1 = FUN_10008b60(param_1);
      local_8 = 0xffffffff;
      FUN_1000734b();
      if (piVar1 != (int *)0x0) {
        ExceptionList = local_14;
        return;
      }
    }
  }
  else {
    ExceptionList = &local_14;
    if (DAT_100e069c == 2) {
      if (param_1 == (uint *)0x0) {
        dwBytes = 0x10;
      }
      else {
        dwBytes = (int)param_1 + 0xfU & 0xfffffff0;
      }
      ExceptionList = &local_14;
      if (dwBytes <= DAT_10020904) {
        ExceptionList = &local_14;
        FUN_10009fed(9);
        local_8 = 1;
        piVar1 = FUN_10009a25(dwBytes >> 4);
        local_8 = 0xffffffff;
        FUN_100073aa();
        if (piVar1 != (int *)0x0) {
          ExceptionList = local_14;
          return;
        }
      }
      goto LAB_100073c3;
    }
  }
  if (param_1 == (uint *)0x0) {
    param_1 = (uint *)0x1;
  }
  dwBytes = (int)param_1 + 0xfU & 0xfffffff0;
LAB_100073c3:
  HeapAlloc(DAT_100e068c,0,dwBytes);
  ExceptionList = local_14;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000734b FUN_1000734b
 * Signature and identifiers may be inferred. Body: 1000734b-10007353
 * Decompiler message: 
 */

void FUN_1000734b(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100073aa FUN_100073aa
 * Signature and identifiers may be inferred. Body: 100073aa-100073b2
 * Decompiler message: 
 */

void FUN_100073aa(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100073e0 FUN_100073e0
 * Signature and identifiers may be inferred. Body: 100073e0-10007449;10007453-100074a1;100074ab-100074c8
 * Decompiler message: 
 */

void __cdecl FUN_100073e0(undefined *param_1)

{
  uint *puVar1;
  int local_2c;
  uint *local_28;
  uint local_24;
  uint *local_20;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019918;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  if (param_1 == (undefined *)0x0) {
    return;
  }
  if (DAT_100e069c == 3) {
    ExceptionList = &local_14;
    FUN_10009fed(9);
    local_8 = 0;
    local_20 = (uint *)FUN_1000880c((int)param_1);
    if (local_20 != (uint *)0x0) {
      FUN_10008837(local_20,(int)param_1);
    }
    local_8 = 0xffffffff;
    FUN_1000744a();
    puVar1 = local_20;
  }
  else {
    ExceptionList = &local_14;
    if (DAT_100e069c != 2) goto LAB_100074ac;
    ExceptionList = &local_14;
    FUN_10009fed(9);
    local_8 = 1;
    local_28 = (uint *)FUN_10009989(param_1,&local_2c,&local_24);
    if (local_28 != (uint *)0x0) {
      FUN_100099e0(local_2c,local_24,(byte *)local_28);
    }
    local_8 = 0xffffffff;
    FUN_100074a2();
    puVar1 = local_28;
  }
  if (puVar1 != (uint *)0x0) {
    ExceptionList = local_14;
    return;
  }
LAB_100074ac:
  HeapFree(DAT_100e068c,0,param_1);
  ExceptionList = local_14;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000744a FUN_1000744a
 * Signature and identifiers may be inferred. Body: 1000744a-10007452
 * Decompiler message: 
 */

void FUN_1000744a(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100074a2 FUN_100074a2
 * Signature and identifiers may be inferred. Body: 100074a2-100074aa
 * Decompiler message: 
 */

void FUN_100074a2(void)

{
  FUN_1000a04e(9);
  return;
}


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


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100075a2 entry
 * Signature and identifiers may be inferred. Body: 100075a2-1000763e
 * Decompiler message: 
 */

int entry(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = param_2;
  iVar2 = DAT_100deb4c;
  if (param_2 != 0) {
    if ((param_2 != 1) && (param_2 != 2)) goto LAB_100075ea;
    if ((DAT_100e06b0 != (code *)0x0) &&
       (iVar2 = (*DAT_100e06b0)(param_1,param_2,param_3), iVar2 == 0)) {
      return 0;
    }
    iVar2 = FUN_100074c9(param_1,param_2);
  }
  if (iVar2 == 0) {
    return 0;
  }
LAB_100075ea:
  iVar2 = FUN_1000ab6a();
  if (param_2 == 1) {
    if (iVar2 != 0) {
      return iVar2;
    }
    FUN_100074c9(param_1,0);
  }
  if ((param_2 != 0) && (param_2 != 3)) {
    return iVar2;
  }
  iVar3 = FUN_100074c9(param_1,param_2);
  param_2 = iVar2;
  if (iVar3 == 0) {
    param_2 = 0;
  }
  if (param_2 != 0) {
    if (DAT_100e06b0 != (code *)0x0) {
      iVar2 = (*DAT_100e06b0)(param_1,iVar1,param_3);
      return iVar2;
    }
    return param_2;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000763f __amsg_exit
 * Signature and identifiers may be inferred. Body: 1000763f-1000766e
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_100deb58 == 1) || ((DAT_100deb58 == 0 && (DAT_100deb5c == 1)))) {
    FUN_1000ab70();
  }
  FUN_1000aba9(param_1);
  (*(code *)PTR___exit_1001e8b8)(0xff);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007672 FUN_10007672
 * Signature and identifiers may be inferred. Body: 10007672-10007683
 * Decompiler message: 
 */

void __fastcall FUN_10007672(void *param_1)

{
  FUN_1000ad89(param_1,0x10000,0x30000);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007684 FUN_10007684
 * Signature and identifiers may be inferred. Body: 10007684-100076c1
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x100076b9) */

undefined4 FUN_10007684(void)

{
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100076c2 FUN_100076c2
 * Signature and identifiers may be inferred. Body: 100076c2-100076ea
 * Decompiler message: 
 */

void FUN_100076c2(void)

{
  HMODULE hModule;
  FARPROC pFVar1;
  
  hModule = GetModuleHandleA("KERNEL32");
  if (hModule != (HMODULE)0x0) {
    pFVar1 = GetProcAddress(hModule,"IsProcessorFeaturePresent");
    if (pFVar1 != (FARPROC)0x0) {
      (*pFVar1)(0);
      return;
    }
  }
  FUN_10007684();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100076eb FUN_100076eb
 * Signature and identifiers may be inferred. Body: 100076eb-10007744
 * Decompiler message: 
 */

void __cdecl FUN_100076eb(char *param_1)

{
  char cVar1;
  char cVar2;
  undefined *this;
  uint uVar3;
  undefined *puVar4;
  
  this = (undefined *)(int)*param_1;
  uVar3 = FUN_1000af97((uint)this);
  if (uVar3 != 0x65) {
    do {
      param_1 = param_1 + 1;
      if (DAT_10020a98 < 2) {
        uVar3 = (byte)PTR_DAT_10020aa4[*param_1 * 2] & 4;
        this = PTR_DAT_10020aa4;
      }
      else {
        puVar4 = (undefined *)0x4;
        uVar3 = FUN_1000af1a(this,(int)*param_1,4);
        this = puVar4;
      }
    } while (uVar3 != 0);
  }
  cVar2 = *param_1;
  *param_1 = DAT_10020a9c;
  do {
    param_1 = param_1 + 1;
    cVar1 = *param_1;
    *param_1 = cVar2;
    cVar2 = cVar1;
  } while (*param_1 != '\0');
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007745 explicit_callback_body_10007745
 * Signature and identifiers may be inferred. Body: 10007745-10007792
 * Decompiler message: 
 */

void explicit_callback_body_10007745(char *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  cVar1 = *param_1;
  while ((cVar1 != '\0' && (cVar1 != DAT_10020a9c))) {
    pcVar2 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar1 = *pcVar2;
  }
  if (*param_1 != '\0') {
    do {
      param_1 = param_1 + 1;
      cVar1 = *param_1;
      pcVar2 = param_1;
      if ((cVar1 == '\0') || (cVar1 == 'e')) break;
    } while (cVar1 != 'E');
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + -1;
    } while (*pcVar2 == '0');
    if (*pcVar2 == DAT_10020a9c) {
      pcVar2 = pcVar3 + -2;
    }
    do {
      cVar1 = *param_1;
      pcVar2 = pcVar2 + 1;
      param_1 = param_1 + 1;
      *pcVar2 = cVar1;
    } while (cVar1 != '\0');
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007793 explicit_callback_body_10007793
 * Signature and identifiers may be inferred. Body: 10007793-100077aa
 * Decompiler message: 
 */

undefined4 explicit_callback_body_10007793(double *param_1)

{
  if (0.0 <= *param_1) {
    return 1;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100077ab __fassign
 * Signature and identifiers may be inferred. Body: 100077ab-100077e8
 * Decompiler message: 
 */

/* Library Function - Single Match
    __fassign
   
   Library: Visual Studio 2003 Release */

void __cdecl __fassign(int flag,char *argument,char *number)

{
  void *in_ECX;
  void *local_c;
  void *local_8;
  
  if (flag != 0) {
    local_c = in_ECX;
    local_8 = in_ECX;
    FUN_1000b4dd(in_ECX,(uint *)&local_c,(byte *)number);
    *(void **)argument = local_c;
    *(void **)(argument + 4) = local_8;
    return;
  }
  FUN_1000b538(in_ECX,(uint *)&number,(byte *)number);
  *(char **)argument = number;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100077e9 FUN_100077e9
 * Signature and identifiers may be inferred. Body: 100077e9-10007849
 * Decompiler message: 
 */

undefined1 * __cdecl FUN_100077e9(undefined8 *param_1,undefined1 *param_2,int param_3,int param_4)

{
  uint local_2c [6];
  int local_14 [4];
  
  FUN_1000b5dc((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),local_14,local_2c);
  FUN_1000b565(param_2 + (uint)(0 < param_3) + (uint)(local_14[0] == 0x2d),param_3 + 1,(int)local_14
              );
  FUN_1000784a(param_2,param_3,param_4,local_14,'\0');
  return param_2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000784a FUN_1000784a
 * Signature and identifiers may be inferred. Body: 1000784a-1000790b
 * Decompiler message: 
 */

undefined1 * __cdecl
FUN_1000784a(undefined1 *param_1,int param_2,int param_3,int *param_4,char param_5)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  uint *puVar3;
  int iVar4;
  
  if (param_5 != '\0') {
    FUN_10007aec(param_1 + (*param_4 == 0x2d),(uint)(0 < param_2));
  }
  puVar1 = param_1;
  if (*param_4 == 0x2d) {
    *param_1 = 0x2d;
    puVar1 = param_1 + 1;
  }
  puVar2 = puVar1;
  if (0 < param_2) {
    puVar2 = puVar1 + 1;
    *puVar1 = puVar1[1];
    *puVar2 = DAT_10020a9c;
  }
  puVar3 = FUN_1000b6f0((uint *)(puVar2 + param_2 + (uint)(param_5 == '\0')),(uint *)"e+000");
  if (param_3 != 0) {
    *(undefined1 *)puVar3 = 0x45;
  }
  if (*(char *)param_4[3] != '0') {
    iVar4 = param_4[1] + -1;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
      *(undefined1 *)((int)puVar3 + 1) = 0x2d;
    }
    if (99 < iVar4) {
      *(char *)((int)puVar3 + 2) = *(char *)((int)puVar3 + 2) + (char)(iVar4 / 100);
      iVar4 = iVar4 % 100;
    }
    if (9 < iVar4) {
      *(char *)((int)puVar3 + 3) = *(char *)((int)puVar3 + 3) + (char)(iVar4 / 10);
      iVar4 = iVar4 % 10;
    }
    *(char *)(puVar3 + 1) = (char)puVar3[1] + (char)iVar4;
  }
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000790c FUN_1000790c
 * Signature and identifiers may be inferred. Body: 1000790c-10007960
 * Decompiler message: 
 */

char * __cdecl FUN_1000790c(undefined8 *param_1,char *param_2,size_t param_3)

{
  uint local_2c [6];
  int local_14;
  int local_10;
  
  FUN_1000b5dc((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),&local_14,local_2c);
  FUN_1000b565(param_2 + (local_14 == 0x2d),local_10 + param_3,(int)&local_14);
  FUN_10007961(param_2,param_3,&local_14,'\0');
  return param_2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007961 FUN_10007961
 * Signature and identifiers may be inferred. Body: 10007961-10007a07
 * Decompiler message: 
 */

char * __cdecl FUN_10007961(char *param_1,size_t param_2,int *param_3,char param_4)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  
  iVar1 = param_3[1];
  if ((param_4 != '\0') && (iVar1 - 1U == param_2)) {
    iVar2 = *param_3;
    param_1[(uint)(iVar2 == 0x2d) + (iVar1 - 1U)] = '0';
    (param_1 + (uint)(iVar2 == 0x2d) + (iVar1 - 1U))[1] = '\0';
  }
  pcVar3 = param_1;
  if (*param_3 == 0x2d) {
    *param_1 = '-';
    pcVar3 = param_1 + 1;
  }
  if (param_3[1] < 1) {
    FUN_10007aec(pcVar3,1);
    *pcVar3 = '0';
    pcVar3 = pcVar3 + 1;
  }
  else {
    pcVar3 = pcVar3 + param_3[1];
  }
  if (0 < (int)param_2) {
    FUN_10007aec(pcVar3,1);
    *pcVar3 = DAT_10020a9c;
    iVar1 = param_3[1];
    if (iVar1 < 0) {
      if ((param_4 != '\0') || (-iVar1 <= (int)param_2)) {
        param_2 = -iVar1;
      }
      FUN_10007aec(pcVar3 + 1,param_2);
      _memset(pcVar3 + 1,0x30,param_2);
    }
  }
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007a08 FUN_10007a08
 * Signature and identifiers may be inferred. Body: 10007a08-10007a9a
 * Decompiler message: 
 */

void __cdecl FUN_10007a08(undefined8 *param_1,char *param_2,size_t param_3,int param_4)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  uint local_2c [6];
  int local_14;
  int local_10;
  
  FUN_1000b5dc((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),&local_14,local_2c);
  iVar1 = local_10 + -1;
  FUN_1000b565(param_2 + (local_14 == 0x2d),param_3,(int)&local_14);
  local_10 = local_10 + -1;
  if ((local_10 < -4) || ((int)param_3 <= local_10)) {
    FUN_1000784a(param_2,param_3,param_4,&local_14,'\x01');
  }
  else {
    pcVar2 = param_2 + (local_14 == 0x2d);
    if (iVar1 < local_10) {
      do {
        pcVar3 = pcVar2;
        pcVar2 = pcVar3 + 1;
      } while (*pcVar3 != '\0');
      pcVar3[-1] = '\0';
    }
    FUN_10007961(param_2,param_3,&local_14,'\x01');
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007a9b __cfltcvt
 * Signature and identifiers may be inferred. Body: 10007a9b-10007aeb
 * Decompiler message: 
 */

/* Library Function - Single Match
    __cfltcvt
   
   Library: Visual Studio 2003 Release */

errno_t __cdecl
__cfltcvt(double *arg,char *buffer,size_t sizeInBytes,int format,int precision,int caps)

{
  char *pcVar1;
  undefined1 *puVar2;
  
  if ((sizeInBytes == 0x65) || (sizeInBytes == 0x45)) {
    puVar2 = FUN_100077e9(arg,buffer,format,precision);
  }
  else {
    if (sizeInBytes == 0x66) {
      pcVar1 = FUN_1000790c(arg,buffer,format);
      return (errno_t)pcVar1;
    }
    puVar2 = (undefined1 *)FUN_10007a08(arg,buffer,format,precision);
  }
  return (errno_t)puVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007aec FUN_10007aec
 * Signature and identifiers may be inferred. Body: 10007aec-10007b10
 * Decompiler message: 
 */

void __cdecl FUN_10007aec(char *param_1,int param_2)

{
  size_t sVar1;
  
  if (param_2 != 0) {
    sVar1 = _strlen(param_1);
    FUN_1000b840((undefined4 *)(param_1 + param_2),(undefined4 *)param_1,sVar1 + 1);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007b11 FUN_10007b11
 * Signature and identifiers may be inferred. Body: 10007b11-10007c28
 * Decompiler message: 
 */

uint __cdecl FUN_10007b11(uint param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  char *pcVar3;
  int *piVar4;
  byte bVar5;
  undefined3 extraout_var;
  undefined *puVar6;
  int *piVar7;
  
  piVar4 = param_2;
  uVar1 = param_2[3];
  uVar2 = param_2[4];
  if (((uVar1 & 0x82) == 0) || ((uVar1 & 0x40) != 0)) {
LAB_10007c1d:
    param_2[3] = uVar1 | 0x20;
  }
  else {
    if ((uVar1 & 1) != 0) {
      param_2[1] = 0;
      if ((uVar1 & 0x10) == 0) goto LAB_10007c1d;
      *param_2 = param_2[2];
      param_2[3] = uVar1 & 0xfffffffe;
    }
    uVar1 = param_2[3];
    param_2[1] = 0;
    param_2 = (int *)0x0;
    piVar4[3] = uVar1 & 0xffffffef | 2;
    if (((uVar1 & 0x10c) == 0) &&
       (((piVar4 != (int *)&DAT_10020d00 && (piVar4 != (int *)&DAT_10020d20)) ||
        (bVar5 = FUN_1000bf10(uVar2), CONCAT31(extraout_var,bVar5) == 0)))) {
      FUN_1000becc(piVar4);
    }
    if ((*(ushort *)(piVar4 + 3) & 0x108) == 0) {
      piVar7 = (int *)0x1;
      param_2 = (int *)FUN_1000bcdc(uVar2,(char *)&param_1,1);
    }
    else {
      pcVar3 = (char *)piVar4[2];
      piVar7 = (int *)(*piVar4 - (int)pcVar3);
      *piVar4 = (int)(pcVar3 + 1);
      piVar4[1] = piVar4[6] + -1;
      if ((int)piVar7 < 1) {
        if (uVar2 == 0xffffffff) {
          puVar6 = &DAT_100209e0;
        }
        else {
          puVar6 = (undefined *)((&DAT_100e0500)[(int)uVar2 >> 5] + (uVar2 & 0x1f) * 0x24);
        }
        if ((puVar6[4] & 0x20) != 0) {
          FUN_1000bc04(uVar2,0,2);
        }
      }
      else {
        param_2 = (int *)FUN_1000bcdc(uVar2,pcVar3,(uint)piVar7);
      }
      *(undefined1 *)piVar4[2] = (undefined1)param_1;
    }
    if (param_2 == piVar7) {
      return param_1 & 0xff;
    }
    piVar4[3] = piVar4[3] | 0x20;
  }
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10007c29 FUN_10007c29
 * Signature and identifiers may be inferred. Body: 10007c29-10008349
 * Decompiler message: 
 */

int __cdecl FUN_10007c29(int *param_1,byte *param_2,undefined4 *param_3)

{
  byte *pbVar1;
  uint uVar2;
  WCHAR *pWVar3;
  WCHAR *pWVar4;
  undefined4 uVar5;
  short *psVar6;
  int *piVar7;
  int iVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  undefined1 *puVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  ulonglong uVar15;
  undefined1 local_24c [511];
  undefined1 local_4d;
  undefined4 local_4c;
  undefined4 local_48;
  uint local_44;
  uint local_40;
  CHAR local_3c [4];
  undefined4 local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  char local_1a;
  char local_19;
  int local_18;
  int local_14;
  undefined1 *local_10;
  WCHAR *local_c;
  uint local_8;
  
  local_34 = 0;
  bVar9 = *param_2;
  local_10 = (undefined1 *)0x0;
  local_18 = 0;
  pbVar1 = param_2;
  do {
    if ((bVar9 == 0) || (param_2 = pbVar1 + 1, local_18 < 0)) {
      return local_18;
    }
    if (((char)bVar9 < ' ') || ('x' < (char)bVar9)) {
      uVar2 = 0;
    }
    else {
      uVar2 = (byte)"GAIsProcessorFeaturePresent"[(char)bVar9 + 0x1a] & 0xf;
    }
    local_34 = (int)(char)(&DAT_10019978)[uVar2 * 8 + local_34] >> 4;
    switch(local_34) {
    case 0:
switchD_10007c97_caseD_0:
      local_28 = 0;
      if ((PTR_DAT_10020aa4[(uint)bVar9 * 2 + 1] & 0x80) != 0) {
        FUN_1000836a((int)(char)bVar9,param_1,&local_18);
        bVar9 = *param_2;
        param_2 = pbVar1 + 2;
      }
      FUN_1000836a((int)(char)bVar9,param_1,&local_18);
      break;
    case 1:
      local_14 = -1;
      local_38 = 0;
      local_2c = 0;
      local_24 = 0;
      local_20 = 0;
      local_8 = 0;
      local_28 = 0;
      break;
    case 2:
      if (bVar9 == 0x20) {
        local_8 = local_8 | 2;
      }
      else if (bVar9 == 0x23) {
        local_8 = local_8 | 0x80;
      }
      else if (bVar9 == 0x2b) {
        local_8 = local_8 | 1;
      }
      else if (bVar9 == 0x2d) {
        local_8 = local_8 | 4;
      }
      else if (bVar9 == 0x30) {
        local_8 = local_8 | 8;
      }
      break;
    case 3:
      if (bVar9 == 0x2a) {
        local_24 = FUN_10008408((int *)&param_3);
        if (local_24 < 0) {
          local_8 = local_8 | 4;
          local_24 = -local_24;
        }
      }
      else {
        local_24 = (char)bVar9 + -0x30 + local_24 * 10;
      }
      break;
    case 4:
      local_14 = 0;
      break;
    case 5:
      if (bVar9 == 0x2a) {
        local_14 = FUN_10008408((int *)&param_3);
        if (local_14 < 0) {
          local_14 = -1;
        }
      }
      else {
        local_14 = (char)bVar9 + -0x30 + local_14 * 10;
      }
      break;
    case 6:
      if (bVar9 == 0x49) {
        if ((*param_2 != 0x36) || (pbVar1[2] != 0x34)) {
          local_34 = 0;
          goto switchD_10007c97_caseD_0;
        }
        param_2 = pbVar1 + 3;
        local_8 = local_8 | 0x8000;
      }
      else if (bVar9 == 0x68) {
        local_8 = local_8 | 0x20;
      }
      else if (bVar9 == 0x6c) {
        local_8 = local_8 | 0x10;
      }
      else if (bVar9 == 0x77) {
        local_8 = local_8 | 0x800;
      }
      break;
    case 7:
      pWVar4 = local_c;
      if ((char)bVar9 < 'h') {
        if ((char)bVar9 < 'e') {
          if ((char)bVar9 < 'Y') {
            if (bVar9 == 0x58) {
LAB_100080a8:
              local_30 = 7;
LAB_100080af:
              local_10 = (undefined1 *)0x10;
              if ((local_8 & 0x80) != 0) {
                local_1a = '0';
                local_19 = (char)local_30 + 'Q';
                local_20 = 2;
              }
              goto LAB_10008119;
            }
            if (bVar9 != 0x43) {
              if ((bVar9 != 0x45) && (bVar9 != 0x47)) {
                if (bVar9 == 0x53) {
                  if ((local_8 & 0x830) == 0) {
                    local_8 = local_8 | 0x800;
                  }
                  goto LAB_10007e56;
                }
                goto LAB_10008233;
              }
              local_38 = 1;
              bVar9 = bVar9 + 0x20;
              goto LAB_10007eb7;
            }
            if ((local_8 & 0x830) == 0) {
              local_8 = local_8 | 0x800;
            }
LAB_10007ee4:
            if ((local_8 & 0x810) == 0) {
              uVar5 = FUN_10008408((int *)&param_3);
              local_24c[0] = (char)uVar5;
              local_10 = (undefined1 *)0x1;
            }
            else {
              uVar5 = FUN_10008425((int *)&param_3);
              local_10 = (undefined1 *)FUN_1000c099(local_24c,(WCHAR)uVar5);
              if ((int)local_10 < 0) {
                local_2c = 1;
              }
            }
            pWVar4 = (WCHAR *)local_24c;
          }
          else if (bVar9 == 0x5a) {
            psVar6 = (short *)FUN_10008408((int *)&param_3);
            if ((psVar6 == (short *)0x0) ||
               (pWVar4 = *(WCHAR **)(psVar6 + 2), pWVar4 == (WCHAR *)0x0)) {
              local_c = (WCHAR *)PTR_DAT_1001e8d4;
              pWVar4 = (WCHAR *)PTR_DAT_1001e8d4;
              goto LAB_10008029;
            }
            if ((local_8 & 0x800) == 0) {
              local_28 = 0;
              local_10 = (undefined1 *)(int)*psVar6;
            }
            else {
              local_28 = 1;
              local_10 = (undefined1 *)((uint)(int)*psVar6 >> 1);
            }
          }
          else {
            if (bVar9 == 99) goto LAB_10007ee4;
            if (bVar9 == 100) goto LAB_1000810e;
          }
        }
        else {
LAB_10007eb7:
          local_8 = local_8 | 0x40;
          pWVar4 = (WCHAR *)local_24c;
          if (local_14 < 0) {
            local_14 = 6;
          }
          else if ((local_14 == 0) && (bVar9 == 0x67)) {
            local_14 = 1;
          }
          local_4c = *param_3;
          local_48 = param_3[1];
          param_3 = param_3 + 2;
          local_c = pWVar4;
          (*(code *)PTR___fptrap_1001e8bc)(&local_4c,local_24c,(int)(char)bVar9,local_14,local_38);
          uVar2 = local_8 & 0x80;
          if ((uVar2 != 0) && (local_14 == 0)) {
            (*(code *)PTR___fptrap_1001e8c8)(local_24c);
          }
          if ((bVar9 == 0x67) && (uVar2 == 0)) {
            (*(code *)PTR___fptrap_1001e8c0)(local_24c);
          }
          if (local_24c[0] == '-') {
            local_8 = local_8 | 0x100;
            pWVar4 = (WCHAR *)(local_24c + 1);
            local_c = pWVar4;
          }
LAB_10008029:
          local_10 = (undefined1 *)_strlen((char *)pWVar4);
          pWVar4 = local_c;
        }
      }
      else {
        if (bVar9 == 0x69) {
LAB_1000810e:
          local_8 = local_8 | 0x40;
        }
        else {
          if (bVar9 == 0x6e) {
            piVar7 = (int *)FUN_10008408((int *)&param_3);
            if ((local_8 & 0x20) == 0) {
              *piVar7 = local_18;
            }
            else {
              *(undefined2 *)piVar7 = (undefined2)local_18;
            }
            local_2c = 1;
            break;
          }
          if (bVar9 == 0x6f) {
            local_10 = (undefined1 *)0x8;
            if ((local_8 & 0x80) != 0) {
              local_8 = local_8 | 0x200;
            }
            goto LAB_10008119;
          }
          if (bVar9 == 0x70) {
            local_14 = 8;
            goto LAB_100080a8;
          }
          if (bVar9 == 0x73) {
LAB_10007e56:
            iVar10 = local_14;
            if (local_14 == -1) {
              iVar10 = 0x7fffffff;
            }
            pWVar3 = (WCHAR *)FUN_10008408((int *)&param_3);
            if ((local_8 & 0x810) == 0) {
              pWVar4 = pWVar3;
              if (pWVar3 == (WCHAR *)0x0) {
                pWVar3 = (WCHAR *)PTR_DAT_1001e8d4;
                pWVar4 = (WCHAR *)PTR_DAT_1001e8d4;
              }
              for (; (iVar10 != 0 && ((char)*pWVar3 != '\0')); pWVar3 = (WCHAR *)((int)pWVar3 + 1))
              {
                iVar10 = iVar10 + -1;
              }
              local_10 = (undefined1 *)((int)pWVar3 - (int)pWVar4);
            }
            else {
              if (pWVar3 == (WCHAR *)0x0) {
                pWVar3 = (WCHAR *)PTR_DAT_1001e8d8;
              }
              local_28 = 1;
              for (pWVar4 = pWVar3; (iVar10 != 0 && (*pWVar4 != L'\0')); pWVar4 = pWVar4 + 1) {
                iVar10 = iVar10 + -1;
              }
              local_10 = (undefined1 *)((int)pWVar4 - (int)pWVar3 >> 1);
              pWVar4 = pWVar3;
            }
            goto LAB_10008233;
          }
          if (bVar9 != 0x75) {
            if (bVar9 != 0x78) goto LAB_10008233;
            local_30 = 0x27;
            goto LAB_100080af;
          }
        }
        local_10 = (undefined1 *)0xa;
LAB_10008119:
        if ((local_8 & 0x8000) == 0) {
          if ((local_8 & 0x20) == 0) {
            if ((local_8 & 0x40) == 0) {
              uVar2 = FUN_10008408((int *)&param_3);
              uVar13 = (ulonglong)uVar2;
              goto LAB_1000816c;
            }
            uVar2 = FUN_10008408((int *)&param_3);
          }
          else if ((local_8 & 0x40) == 0) {
            uVar2 = FUN_10008408((int *)&param_3);
            uVar2 = uVar2 & 0xffff;
          }
          else {
            uVar5 = FUN_10008408((int *)&param_3);
            uVar2 = (uint)(short)uVar5;
          }
          uVar13 = (ulonglong)(int)uVar2;
        }
        else {
          uVar13 = FUN_10008415((int *)&param_3);
        }
LAB_1000816c:
        iVar10 = (int)(uVar13 >> 0x20);
        if ((((local_8 & 0x40) != 0) && (iVar10 == 0 || (longlong)uVar13 < 0)) &&
           ((longlong)uVar13 < 0)) {
          local_8 = local_8 | 0x100;
          uVar13 = CONCAT44(-(iVar10 + (uint)((int)uVar13 != 0)),-(int)uVar13);
        }
        uVar2 = (uint)(uVar13 >> 0x20);
        uVar15 = uVar13 & 0xffffffff;
        if ((local_8 & 0x8000) == 0) {
          uVar2 = 0;
        }
        if (local_14 < 0) {
          local_14 = 1;
        }
        else {
          local_8 = local_8 & 0xfffffff7;
        }
        if ((int)uVar13 == 0 && uVar2 == 0) {
          local_20 = 0;
        }
        local_c = (WCHAR *)&local_4d;
        while( true ) {
          uVar11 = (uint)uVar15;
          iVar10 = local_14 + -1;
          if ((local_14 < 1) && (uVar11 == 0 && uVar2 == 0)) break;
          local_40 = (int)local_10 >> 0x1f;
          local_44 = (uint)local_10;
          local_14 = iVar10;
          uVar14 = __aullrem(uVar11,uVar2,(uint)local_10,local_40);
          iVar10 = (int)uVar14 + 0x30;
          uVar15 = __aulldiv(uVar11,uVar2,local_44,local_40);
          uVar2 = (uint)(uVar15 >> 0x20);
          if (0x39 < iVar10) {
            iVar10 = iVar10 + local_30;
          }
          pWVar4 = (WCHAR *)((int)local_c + -1);
          *(char *)local_c = (char)iVar10;
          local_c = pWVar4;
        }
        iVar8 = -(int)local_c;
        local_10 = &local_4d + iVar8;
        pWVar4 = (WCHAR *)((int)local_c + 1);
        local_14 = iVar10;
        if (((local_8 & 0x200) != 0) &&
           ((*(char *)pWVar4 != '0' || (local_10 == (undefined1 *)0x0)))) {
          *(char *)local_c = '0';
          local_10 = (undefined1 *)((int)&local_4c + iVar8);
          pWVar4 = local_c;
        }
      }
LAB_10008233:
      local_c = pWVar4;
      uVar2 = local_8;
      if (local_2c == 0) {
        if ((local_8 & 0x40) != 0) {
          if ((local_8 & 0x100) == 0) {
            if ((local_8 & 1) == 0) {
              if ((local_8 & 2) == 0) goto LAB_1000826b;
              local_1a = ' ';
            }
            else {
              local_1a = '+';
            }
          }
          else {
            local_1a = '-';
          }
          local_20 = 1;
        }
LAB_1000826b:
        iVar10 = (local_24 - local_20) - (int)local_10;
        if ((local_8 & 0xc) == 0) {
          FUN_1000839f(0x20,iVar10,param_1,&local_18);
        }
        FUN_100083d0(&local_1a,local_20,param_1,&local_18);
        if (((uVar2 & 8) != 0) && ((uVar2 & 4) == 0)) {
          FUN_1000839f(0x30,iVar10,param_1,&local_18);
        }
        if ((local_28 == 0) || (puVar12 = local_10, pWVar4 = local_c, (int)local_10 < 1)) {
          FUN_100083d0((char *)local_c,(int)local_10,param_1,&local_18);
        }
        else {
          do {
            puVar12 = puVar12 + -1;
            iVar8 = FUN_1000c099(local_3c,*pWVar4);
            if (iVar8 < 1) break;
            FUN_100083d0(local_3c,iVar8,param_1,&local_18);
            pWVar4 = pWVar4 + 1;
          } while (puVar12 != (undefined1 *)0x0);
        }
        if ((local_8 & 4) != 0) {
          FUN_1000839f(0x20,iVar10,param_1,&local_18);
        }
      }
    }
    bVar9 = *param_2;
    pbVar1 = param_2;
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000836a FUN_1000836a
 * Signature and identifiers may be inferred. Body: 1000836a-1000839e
 * Decompiler message: 
 */

void __cdecl FUN_1000836a(uint param_1,int *param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  
  piVar1 = param_2 + 1;
  *piVar1 = *piVar1 + -1;
  if (*piVar1 < 0) {
    uVar2 = FUN_10007b11(param_1,param_2);
  }
  else {
    *(undefined1 *)*param_2 = (undefined1)param_1;
    *param_2 = *param_2 + 1;
    uVar2 = param_1 & 0xff;
  }
  if (uVar2 == 0xffffffff) {
    *param_3 = -1;
    return;
  }
  *param_3 = *param_3 + 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000839f FUN_1000839f
 * Signature and identifiers may be inferred. Body: 1000839f-100083cf
 * Decompiler message: 
 */

void __cdecl FUN_1000839f(uint param_1,int param_2,int *param_3,int *param_4)

{
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    FUN_1000836a(param_1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100083d0 FUN_100083d0
 * Signature and identifiers may be inferred. Body: 100083d0-10008407
 * Decompiler message: 
 */

void __cdecl FUN_100083d0(char *param_1,int param_2,int *param_3,int *param_4)

{
  char cVar1;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    FUN_1000836a((int)cVar1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008408 FUN_10008408
 * Signature and identifiers may be inferred. Body: 10008408-10008414
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008408(int *param_1)

{
  *param_1 = *param_1 + 4;
  return *(undefined4 *)(*param_1 + -4);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008415 FUN_10008415
 * Signature and identifiers may be inferred. Body: 10008415-10008424
 * Decompiler message: 
 */

undefined8 __cdecl FUN_10008415(int *param_1)

{
  *param_1 = *param_1 + 8;
  return *(undefined8 *)(*param_1 + -8);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008425 FUN_10008425
 * Signature and identifiers may be inferred. Body: 10008425-10008432
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008425(int *param_1)

{
  *param_1 = *param_1 + 4;
  return CONCAT22((short)((uint)*param_1 >> 0x10),*(undefined2 *)(*param_1 + -4));
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008433 gap_routine_10008433
 * Signature and identifiers may be inferred. Body: 10008433-10008456
 * Decompiler message: 
 */

undefined4 gap_routine_10008433(undefined4 param_1)

{
  undefined4 uVar1;
  
  FUN_10009fed(9);
  uVar1 = DAT_100deb64;
  DAT_100deb64 = param_1;
  FUN_1000a04e(9);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008457 gap_routine_10008457
 * Signature and identifiers may be inferred. Body: 10008457-1000845c
 * Decompiler message: 
 */

undefined4 gap_routine_10008457(void)

{
  return DAT_100deb64;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000845d FUN_1000845d
 * Signature and identifiers may be inferred. Body: 1000845d-10008477
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000845d(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_100deb64 != (code *)0x0) {
    iVar1 = (*DAT_100deb64)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008478 FUN_10008478
 * Signature and identifiers may be inferred. Body: 10008478-100084a4
 * Decompiler message: 
 */

void __cdecl FUN_10008478(undefined4 *param_1)

{
  int iVar1;
  HMODULE pHVar2;
  
  *param_1 = 0;
  pHVar2 = GetModuleHandleA((LPCSTR)0x0);
  if (((short)pHVar2->unused == 0x5a4d) && (iVar1 = pHVar2[0xf].unused, iVar1 != 0)) {
    *(undefined1 *)param_1 = *(undefined1 *)((int)&pHVar2[6].unused + iVar1 + 2);
    *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)&pHVar2[6].unused + iVar1 + 3);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100084a5 FUN_100084a5
 * Signature and identifiers may be inferred. Body: 100084a5-100085ec
 * Decompiler message: 
 */

int FUN_100084a5(void)

{
  char cVar1;
  byte bVar2;
  BOOL BVar3;
  DWORD DVar4;
  int iVar5;
  byte *pbVar6;
  char *pcVar7;
  byte *this;
  byte unaff_BL;
  char local_1230 [4240];
  char local_1a0 [260];
  DWORD local_9c;
  uint local_98;
  DWORD local_8c;
  CHAR aCStackY_18 [4];
  
  FUN_1000c610();
  local_9c = 0x94;
  BVar3 = GetVersionExA((LPOSVERSIONINFOA)&local_9c);
  if (((BVar3 == 0) || (local_8c != 2)) || (local_98 < 5)) {
    aCStackY_18[0] = -1;
    aCStackY_18[1] = -0x7c;
    aCStackY_18[2] = '\0';
    aCStackY_18[3] = '\x10';
    DVar4 = GetEnvironmentVariableA("__MSVCRT_HEAP_SELECT",local_1230,0x1090);
    if (DVar4 != 0) {
      pcVar7 = local_1230;
      while (local_1230[0] != '\0') {
        cVar1 = *pcVar7;
        if (('`' < cVar1) && (cVar1 < '{')) {
          *pcVar7 = cVar1 + -0x20;
        }
        pcVar7 = pcVar7 + 1;
        local_1230[0] = *pcVar7;
      }
      aCStackY_18[0] = '=';
      aCStackY_18[1] = -0x7b;
      aCStackY_18[2] = '\0';
      aCStackY_18[3] = '\x10';
      iVar5 = _strncmp("__GLOBAL_HEAP_SELECTED",local_1230,0x16);
      if (iVar5 == 0) {
        pcVar7 = local_1230;
      }
      else {
        aCStackY_18[0] = '_';
        aCStackY_18[1] = -0x7b;
        aCStackY_18[2] = '\0';
        aCStackY_18[3] = '\x10';
        GetModuleFileNameA((HMODULE)0x0,local_1a0,0x104);
        pcVar7 = local_1a0;
        while (local_1a0[0] != '\0') {
          cVar1 = *pcVar7;
          if (('`' < cVar1) && (cVar1 < '{')) {
            *pcVar7 = cVar1 + -0x20;
          }
          pcVar7 = pcVar7 + 1;
          local_1a0[0] = *pcVar7;
        }
        pcVar7 = _strstr(local_1230,local_1a0);
      }
      if ((pcVar7 != (char *)0x0) && (pcVar7 = _strchr(pcVar7,0x2c), pcVar7 != (char *)0x0)) {
        pbVar6 = (byte *)(pcVar7 + 1);
        bVar2 = *pbVar6;
        this = pbVar6;
        while (bVar2 != 0) {
          if (*this == 0x3b) {
            *this = 0;
          }
          else {
            this = this + 1;
          }
          bVar2 = *this;
        }
        aCStackY_18[0] = -0x3b;
        aCStackY_18[1] = -0x7b;
        aCStackY_18[2] = '\0';
        aCStackY_18[3] = '\x10';
        iVar5 = FUN_1000c245(this,pbVar6,(int *)0x0,&DAT_0000000a);
        if (iVar5 == 2) {
          return 2;
        }
        if (iVar5 == 3) {
          return 3;
        }
        if (iVar5 == 1) {
          return 1;
        }
      }
    }
    FUN_10008478((undefined4 *)&stack0xfffffff8);
    iVar5 = 3 - (uint)(unaff_BL < 6);
  }
  else {
    iVar5 = 1;
  }
  return iVar5;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100085ed FUN_100085ed
 * Signature and identifiers may be inferred. Body: 100085ed-10008649
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100085ed(int param_1)

{
  undefined **ppuVar1;
  
  DAT_100e068c = HeapCreate((uint)(param_1 == 0),0x1000,0);
  if (DAT_100e068c != (HANDLE)0x0) {
    DAT_100e069c = FUN_100084a5();
    if (DAT_100e069c == 3) {
      ppuVar1 = (undefined **)FUN_100087c4(0x3f8);
    }
    else {
      if (DAT_100e069c != 2) {
        return 1;
      }
      ppuVar1 = FUN_1000972d();
    }
    if (ppuVar1 != (undefined **)0x0) {
      return 1;
    }
    HeapDestroy(DAT_100e068c);
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000864a FUN_1000864a
 * Signature and identifiers may be inferred. Body: 1000864a-100086f1
 * Decompiler message: 
 */

void FUN_1000864a(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  if (DAT_100e069c == 3) {
    iVar1 = 0;
    if (0 < DAT_100e0680) {
      puVar2 = (undefined4 *)((int)DAT_100e0684 + 0xc);
      do {
        VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
        VirtualFree((LPVOID)*puVar2,0,0x8000);
        HeapFree(DAT_100e068c,0,(LPVOID)puVar2[1]);
        puVar2 = puVar2 + 5;
        iVar1 = iVar1 + 1;
      } while (iVar1 < DAT_100e0680);
    }
    HeapFree(DAT_100e068c,0,DAT_100e0684);
  }
  else if (DAT_100e069c == 2) {
    ppuVar3 = &PTR_LOOP_1001e8e0;
    do {
      if (ppuVar3[4] != (undefined *)0x0) {
        VirtualFree(ppuVar3[4],0,0x8000);
      }
      ppuVar3 = (undefined **)*ppuVar3;
    } while (ppuVar3 != &PTR_LOOP_1001e8e0);
  }
  HeapDestroy(DAT_100e068c);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100086f2 gap_routine_100086f2
 * Signature and identifiers may be inferred. Body: 100086f2-10008710
 * Decompiler message: 
 */

uint gap_routine_100086f2(void)

{
  if (DAT_100e069c == 3) {
    return DAT_100e0688;
  }
  return ~-(uint)(DAT_100e069c != 2) & DAT_10020904;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008711 FUN_10008711
 * Signature and identifiers may be inferred. Body: 10008711-100087c3
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008711(uint param_1)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  
  uVar3 = param_1;
  if (DAT_100e069c == 3) {
    if (param_1 < 0x3f9) {
      DAT_100e0688 = param_1;
      return 1;
    }
  }
  else if (DAT_100e069c == 2) {
    uVar3 = param_1 + 0xf & 0xfffffff0;
    if (uVar3 < 0x781) {
      DAT_10020904 = uVar3;
      return 1;
    }
  }
  else if ((DAT_100e069c == 1) && (param_1 != 0)) {
    FUN_10008478(&param_1);
    if ((byte)param_1 < 6) {
      uVar3 = uVar3 + 0xf & 0xfffffff0;
      if ((uVar3 < 0x781) && (ppuVar2 = FUN_1000972d(), ppuVar2 != (undefined **)0x0)) {
        DAT_10020904 = uVar3;
        DAT_100e069c = 2;
        return 1;
      }
    }
    else if ((uVar3 < 0x3f9) && (iVar1 = FUN_100087c4(uVar3), iVar1 != 0)) {
      DAT_100e0688 = uVar3;
      DAT_100e069c = 3;
      return 1;
    }
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100087c4 FUN_100087c4
 * Signature and identifiers may be inferred. Body: 100087c4-1000880b
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100087c4(undefined4 param_1)

{
  DAT_100e0684 = HeapAlloc(DAT_100e068c,0,0x140);
  if (DAT_100e0684 == (LPVOID)0x0) {
    return 0;
  }
  DAT_100e067c = 0;
  DAT_100e0680 = 0;
  DAT_100e0674 = DAT_100e0684;
  DAT_100e0688 = param_1;
  DAT_100e065c = 0x10;
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000880c FUN_1000880c
 * Signature and identifiers may be inferred. Body: 1000880c-10008836
 * Decompiler message: 
 */

uint __cdecl FUN_1000880c(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_100e0684;
  while( true ) {
    if (DAT_100e0684 + DAT_100e0680 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008837 FUN_10008837
 * Signature and identifiers may be inferred. Body: 10008837-10008b5f
 * Decompiler message: 
 */

void __cdecl FUN_10008837(uint *param_1,int param_2)

{
  char *pcVar1;
  uint *puVar2;
  int *piVar3;
  char cVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  byte bVar8;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  uint uVar14;
  uint local_8;
  
  uVar5 = param_1[4];
  puVar12 = (uint *)(param_2 + -4);
  uVar14 = param_2 - param_1[3] >> 0xf;
  piVar3 = (int *)(uVar14 * 0x204 + 0x144 + uVar5);
  uVar13 = *puVar12;
  local_8 = uVar13 - 1;
  if ((local_8 & 1) == 0) {
    uVar6 = *(uint *)(local_8 + (int)puVar12);
    uVar7 = *(uint *)(param_2 + -8);
    if ((uVar6 & 1) == 0) {
      uVar9 = ((int)uVar6 >> 4) - 1;
      if (0x3f < uVar9) {
        uVar9 = 0x3f;
      }
      if (*(int *)((int)puVar12 + uVar13 + 3) == *(int *)((int)puVar12 + uVar13 + 7)) {
        if (uVar9 < 0x20) {
          pcVar1 = (char *)(uVar9 + 4 + uVar5);
          uVar9 = ~(0x80000000U >> ((byte)uVar9 & 0x1f));
          puVar10 = (uint *)(uVar5 + 0x44 + uVar14 * 4);
          *puVar10 = *puVar10 & uVar9;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            *param_1 = *param_1 & uVar9;
          }
        }
        else {
          pcVar1 = (char *)(uVar9 + 4 + uVar5);
          uVar9 = ~(0x80000000U >> ((byte)uVar9 - 0x20 & 0x1f));
          puVar10 = (uint *)(uVar5 + 0xc4 + uVar14 * 4);
          *puVar10 = *puVar10 & uVar9;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            param_1[1] = param_1[1] & uVar9;
          }
        }
      }
      local_8 = local_8 + uVar6;
      *(undefined4 *)(*(int *)((int)puVar12 + uVar13 + 7) + 4) =
           *(undefined4 *)((int)puVar12 + uVar13 + 3);
      *(undefined4 *)(*(int *)((int)puVar12 + uVar13 + 3) + 8) =
           *(undefined4 *)((int)puVar12 + uVar13 + 7);
    }
    puVar10 = (uint *)(((int)local_8 >> 4) - 1);
    if ((uint *)0x3f < puVar10) {
      puVar10 = (uint *)0x3f;
    }
    puVar11 = param_1;
    if ((uVar7 & 1) == 0) {
      puVar12 = (uint *)((int)puVar12 - uVar7);
      puVar11 = (uint *)(((int)uVar7 >> 4) - 1);
      if ((uint *)0x3f < puVar11) {
        puVar11 = (uint *)0x3f;
      }
      local_8 = local_8 + uVar7;
      puVar10 = (uint *)(((int)local_8 >> 4) - 1);
      if ((uint *)0x3f < puVar10) {
        puVar10 = (uint *)0x3f;
      }
      if (puVar11 != puVar10) {
        if (puVar12[1] == puVar12[2]) {
          if (puVar11 < (uint *)0x20) {
            uVar13 = ~(0x80000000U >> ((byte)puVar11 & 0x1f));
            puVar2 = (uint *)(uVar5 + 0x44 + uVar14 * 4);
            *puVar2 = *puVar2 & uVar13;
            pcVar1 = (char *)((int)puVar11 + uVar5 + 4);
            *pcVar1 = *pcVar1 + -1;
            if (*pcVar1 == '\0') {
              *param_1 = *param_1 & uVar13;
            }
          }
          else {
            uVar13 = ~(0x80000000U >> ((byte)puVar11 - 0x20 & 0x1f));
            puVar2 = (uint *)(uVar5 + 0xc4 + uVar14 * 4);
            *puVar2 = *puVar2 & uVar13;
            pcVar1 = (char *)((int)puVar11 + uVar5 + 4);
            *pcVar1 = *pcVar1 + -1;
            if (*pcVar1 == '\0') {
              param_1[1] = param_1[1] & uVar13;
            }
          }
        }
        *(uint *)(puVar12[2] + 4) = puVar12[1];
        *(uint *)(puVar12[1] + 8) = puVar12[2];
      }
    }
    if (((uVar7 & 1) != 0) || (puVar11 != puVar10)) {
      puVar12[1] = piVar3[(int)puVar10 * 2 + 1];
      puVar12[2] = (uint)(piVar3 + (int)puVar10 * 2);
      (piVar3 + (int)puVar10 * 2)[1] = (int)puVar12;
      *(uint **)(puVar12[1] + 8) = puVar12;
      if (puVar12[1] == puVar12[2]) {
        cVar4 = *(char *)((int)puVar10 + uVar5 + 4);
        *(char *)((int)puVar10 + uVar5 + 4) = cVar4 + '\x01';
        bVar8 = (byte)puVar10;
        if (puVar10 < (uint *)0x20) {
          if (cVar4 == '\0') {
            *param_1 = *param_1 | 0x80000000U >> (bVar8 & 0x1f);
          }
          puVar10 = (uint *)(uVar5 + 0x44 + uVar14 * 4);
          *puVar10 = *puVar10 | 0x80000000U >> (bVar8 & 0x1f);
        }
        else {
          if (cVar4 == '\0') {
            param_1[1] = param_1[1] | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
          }
          puVar10 = (uint *)(uVar5 + 0xc4 + uVar14 * 4);
          *puVar10 = *puVar10 | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
        }
      }
    }
    *puVar12 = local_8;
    *(uint *)((local_8 - 4) + (int)puVar12) = local_8;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      if (DAT_100e067c != (uint *)0x0) {
        VirtualFree((LPVOID)(DAT_100e0670 * 0x8000 + DAT_100e067c[3]),0x8000,0x4000);
        DAT_100e067c[2] = DAT_100e067c[2] | 0x80000000U >> ((byte)DAT_100e0670 & 0x1f);
        *(undefined4 *)(DAT_100e067c[4] + 0xc4 + DAT_100e0670 * 4) = 0;
        *(char *)(DAT_100e067c[4] + 0x43) = *(char *)(DAT_100e067c[4] + 0x43) + -1;
        if (*(char *)(DAT_100e067c[4] + 0x43) == '\0') {
          DAT_100e067c[1] = DAT_100e067c[1] & 0xfffffffe;
        }
        if (DAT_100e067c[2] == 0xffffffff) {
          VirtualFree((LPVOID)DAT_100e067c[3],0,0x8000);
          HeapFree(DAT_100e068c,0,(LPVOID)DAT_100e067c[4]);
          FUN_1000b840(DAT_100e067c,DAT_100e067c + 5,
                       (DAT_100e0680 * 0x14 - (int)DAT_100e067c) + -0x14 + DAT_100e0684);
          DAT_100e0680 = DAT_100e0680 + -1;
          if (DAT_100e067c < param_1) {
            param_1 = param_1 + -5;
          }
          DAT_100e0674 = DAT_100e0684;
        }
      }
      DAT_100e067c = param_1;
      DAT_100e0670 = uVar14;
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008b60 FUN_10008b60
 * Signature and identifiers may be inferred. Body: 10008b60-10008e68
 * Decompiler message: 
 */

int * __cdecl FUN_10008b60(uint *param_1)

{
  char *pcVar1;
  int *piVar2;
  char cVar3;
  int *piVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int *piVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  int iVar14;
  uint local_10;
  uint local_c;
  int local_8;
  
  puVar8 = DAT_100e0684 + DAT_100e0680 * 5;
  uVar6 = (int)param_1 + 0x17U & 0xfffffff0;
  iVar7 = ((int)((int)param_1 + 0x17U) >> 4) + -1;
  bVar5 = (byte)iVar7;
  param_1 = DAT_100e0674;
  if (iVar7 < 0x20) {
    local_10 = 0xffffffff >> (bVar5 & 0x1f);
    local_c = 0xffffffff;
  }
  else {
    local_c = 0xffffffff >> (bVar5 - 0x20 & 0x1f);
    local_10 = 0;
  }
  for (; (param_1 < puVar8 && ((param_1[1] & local_c) == 0 && (*param_1 & local_10) == 0));
      param_1 = param_1 + 5) {
  }
  puVar11 = DAT_100e0684;
  if (param_1 == puVar8) {
    for (; (puVar11 < DAT_100e0674 && ((puVar11[1] & local_c) == 0 && (*puVar11 & local_10) == 0));
        puVar11 = puVar11 + 5) {
    }
    param_1 = puVar11;
    if (puVar11 == DAT_100e0674) {
      for (; (puVar11 < puVar8 && (puVar11[2] == 0)); puVar11 = puVar11 + 5) {
      }
      puVar12 = DAT_100e0684;
      param_1 = puVar11;
      if (puVar11 == puVar8) {
        for (; (puVar12 < DAT_100e0674 && (puVar12[2] == 0)); puVar12 = puVar12 + 5) {
        }
        param_1 = puVar12;
        if ((puVar12 == DAT_100e0674) && (param_1 = FUN_10008e69(), param_1 == (uint *)0x0)) {
          return (int *)0x0;
        }
      }
      iVar7 = FUN_10008f1a((int)param_1);
      *(int *)param_1[4] = iVar7;
      if (*(int *)param_1[4] == -1) {
        return (int *)0x0;
      }
    }
  }
  piVar4 = (int *)param_1[4];
  local_8 = *piVar4;
  if ((local_8 == -1) ||
     ((piVar4[local_8 + 0x31] & local_c) == 0 && (piVar4[local_8 + 0x11] & local_10) == 0)) {
    local_8 = 0;
    puVar8 = (uint *)(piVar4 + 0x11);
    if ((piVar4[0x31] & local_c) == 0 && (piVar4[0x11] & local_10) == 0) {
      do {
        puVar11 = puVar8 + 0x21;
        local_8 = local_8 + 1;
        puVar8 = puVar8 + 1;
      } while ((*puVar11 & local_c) == 0 && (local_10 & *puVar8) == 0);
    }
  }
  iVar7 = 0;
  piVar2 = piVar4 + local_8 * 0x81 + 0x51;
  local_10 = piVar4[local_8 + 0x11] & local_10;
  if (local_10 == 0) {
    local_10 = piVar4[local_8 + 0x31] & local_c;
    iVar7 = 0x20;
  }
  for (; -1 < (int)local_10; local_10 = local_10 << 1) {
    iVar7 = iVar7 + 1;
  }
  piVar10 = (int *)piVar2[iVar7 * 2 + 1];
  iVar9 = *piVar10 - uVar6;
  iVar14 = (iVar9 >> 4) + -1;
  if (0x3f < iVar14) {
    iVar14 = 0x3f;
  }
  DAT_100e0674 = param_1;
  if (iVar14 != iVar7) {
    if (piVar10[1] == piVar10[2]) {
      if (iVar7 < 0x20) {
        pcVar1 = (char *)((int)piVar4 + iVar7 + 4);
        uVar13 = ~(0x80000000U >> ((byte)iVar7 & 0x1f));
        piVar4[local_8 + 0x11] = uVar13 & piVar4[local_8 + 0x11];
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          *param_1 = *param_1 & uVar13;
        }
      }
      else {
        pcVar1 = (char *)((int)piVar4 + iVar7 + 4);
        uVar13 = ~(0x80000000U >> ((byte)iVar7 - 0x20 & 0x1f));
        piVar4[local_8 + 0x31] = piVar4[local_8 + 0x31] & uVar13;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          param_1[1] = param_1[1] & uVar13;
        }
      }
    }
    *(int *)(piVar10[2] + 4) = piVar10[1];
    *(int *)(piVar10[1] + 8) = piVar10[2];
    if (iVar9 == 0) goto LAB_10008e26;
    piVar10[1] = piVar2[iVar14 * 2 + 1];
    piVar10[2] = (int)(piVar2 + iVar14 * 2);
    (piVar2 + iVar14 * 2)[1] = (int)piVar10;
    *(int **)(piVar10[1] + 8) = piVar10;
    if (piVar10[1] == piVar10[2]) {
      cVar3 = *(char *)(iVar14 + 4 + (int)piVar4);
      bVar5 = (byte)iVar14;
      if (iVar14 < 0x20) {
        *(char *)(iVar14 + 4 + (int)piVar4) = cVar3 + '\x01';
        if (cVar3 == '\0') {
          *param_1 = *param_1 | 0x80000000U >> (bVar5 & 0x1f);
        }
        piVar4[local_8 + 0x11] = piVar4[local_8 + 0x11] | 0x80000000U >> (bVar5 & 0x1f);
      }
      else {
        *(char *)(iVar14 + 4 + (int)piVar4) = cVar3 + '\x01';
        if (cVar3 == '\0') {
          param_1[1] = param_1[1] | 0x80000000U >> (bVar5 - 0x20 & 0x1f);
        }
        piVar4[local_8 + 0x31] = piVar4[local_8 + 0x31] | 0x80000000U >> (bVar5 - 0x20 & 0x1f);
      }
    }
  }
  if (iVar9 != 0) {
    *piVar10 = iVar9;
    *(int *)(iVar9 + -4 + (int)piVar10) = iVar9;
  }
LAB_10008e26:
  piVar10 = (int *)((int)piVar10 + iVar9);
  *piVar10 = uVar6 + 1;
  *(uint *)((int)piVar10 + (uVar6 - 4)) = uVar6 + 1;
  iVar7 = *piVar2;
  *piVar2 = iVar7 + 1;
  if (((iVar7 == 0) && (param_1 == DAT_100e067c)) && (local_8 == DAT_100e0670)) {
    DAT_100e067c = (uint *)0x0;
  }
  *piVar4 = local_8;
  return piVar10 + 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008e69 FUN_10008e69
 * Signature and identifiers may be inferred. Body: 10008e69-10008f19
 * Decompiler message: 
 */

undefined4 * FUN_10008e69(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_100e0680 == DAT_100e065c) {
    pvVar2 = HeapReAlloc(DAT_100e068c,0,DAT_100e0684,(DAT_100e065c * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_100e065c = DAT_100e065c + 0x10;
    DAT_100e0684 = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_100e0684 + DAT_100e0680 * 0x14);
  pvVar2 = HeapAlloc(DAT_100e068c,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_100e0680 = DAT_100e0680 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_100e068c,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008f1a FUN_10008f1a
 * Signature and identifiers may be inferred. Body: 10008f1a-10009014
 * Decompiler message: 
 */

int __cdecl FUN_10008f1a(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  LPVOID pvVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int *lpAddress;
  
  iVar3 = *(int *)(param_1 + 0x10);
  iVar9 = 0;
  for (iVar4 = *(int *)(param_1 + 8); -1 < iVar4; iVar4 = iVar4 << 1) {
    iVar9 = iVar9 + 1;
  }
  iVar8 = 0x3f;
  iVar4 = iVar9 * 0x204 + 0x144 + iVar3;
  iVar5 = iVar4;
  do {
    *(int *)(iVar5 + 8) = iVar5;
    *(int *)(iVar5 + 4) = iVar5;
    iVar5 = iVar5 + 8;
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  lpAddress = (int *)(iVar9 * 0x8000 + *(int *)(param_1 + 0xc));
  pvVar6 = VirtualAlloc(lpAddress,0x8000,0x1000,4);
  if (pvVar6 == (LPVOID)0x0) {
    iVar9 = -1;
  }
  else {
    if (lpAddress <= lpAddress + 0x1c00) {
      piVar7 = lpAddress + 4;
      do {
        piVar7[-2] = -1;
        piVar7[0x3fb] = -1;
        piVar7[-1] = 0xff0;
        *piVar7 = (int)(piVar7 + 0x3ff);
        piVar7[1] = (int)(piVar7 + -0x401);
        piVar7[0x3fa] = 0xff0;
        piVar1 = piVar7 + 0x3fc;
        piVar7 = piVar7 + 0x400;
      } while (piVar1 <= lpAddress + 0x1c00);
    }
    *(int **)(iVar4 + 0x1fc) = lpAddress + 3;
    lpAddress[5] = iVar4 + 0x1f8;
    *(int **)(iVar4 + 0x200) = lpAddress + 0x1c03;
    lpAddress[0x1c04] = iVar4 + 0x1f8;
    *(undefined4 *)(iVar3 + 0x44 + iVar9 * 4) = 0;
    *(undefined4 *)(iVar3 + 0xc4 + iVar9 * 4) = 1;
    cVar2 = *(char *)(iVar3 + 0x43);
    *(char *)(iVar3 + 0x43) = cVar2 + '\x01';
    if (cVar2 == '\0') {
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | 1;
    }
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & ~(0x80000000U >> ((byte)iVar9 & 0x1f));
  }
  return iVar9;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009015 FUN_10009015
 * Signature and identifiers may be inferred. Body: 10009015-1000930a
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10009015(uint *param_1,int param_2,int param_3)

{
  char *pcVar1;
  int *piVar2;
  int iVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  byte bVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint local_c;
  
  uVar5 = param_1[4];
  uVar12 = param_3 + 0x17U & 0xfffffff0;
  uVar10 = param_2 - param_1[3] >> 0xf;
  iVar3 = uVar10 * 0x204 + 0x144 + uVar5;
  iVar6 = *(int *)(param_2 + -4);
  iVar9 = iVar6 + -1;
  uVar13 = *(uint *)(iVar6 + -5 + param_2);
  iVar6 = iVar6 + -5 + param_2;
  if (iVar9 < (int)uVar12) {
    if (((uVar13 & 1) != 0) || ((int)(uVar13 + iVar9) < (int)uVar12)) {
      return 0;
    }
    local_c = ((int)uVar13 >> 4) - 1;
    if (0x3f < local_c) {
      local_c = 0x3f;
    }
    if (*(int *)(iVar6 + 4) == *(int *)(iVar6 + 8)) {
      if (local_c < 0x20) {
        pcVar1 = (char *)(local_c + 4 + uVar5);
        uVar11 = ~(0x80000000U >> ((byte)local_c & 0x1f));
        puVar7 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
        *puVar7 = *puVar7 & uVar11;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          *param_1 = *param_1 & uVar11;
        }
      }
      else {
        pcVar1 = (char *)(local_c + 4 + uVar5);
        uVar11 = ~(0x80000000U >> ((byte)local_c - 0x20 & 0x1f));
        puVar7 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
        *puVar7 = *puVar7 & uVar11;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          param_1[1] = param_1[1] & uVar11;
        }
      }
    }
    *(undefined4 *)(*(int *)(iVar6 + 8) + 4) = *(undefined4 *)(iVar6 + 4);
    *(undefined4 *)(*(int *)(iVar6 + 4) + 8) = *(undefined4 *)(iVar6 + 8);
    iVar6 = uVar13 + (iVar9 - uVar12);
    if (0 < iVar6) {
      uVar13 = (iVar6 >> 4) - 1;
      iVar9 = param_2 + -4 + uVar12;
      if (0x3f < uVar13) {
        uVar13 = 0x3f;
      }
      iVar3 = iVar3 + uVar13 * 8;
      *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(iVar3 + 4);
      *(int *)(iVar9 + 8) = iVar3;
      *(int *)(iVar3 + 4) = iVar9;
      *(int *)(*(int *)(iVar9 + 4) + 8) = iVar9;
      if (*(int *)(iVar9 + 4) == *(int *)(iVar9 + 8)) {
        cVar4 = *(char *)(uVar13 + 4 + uVar5);
        *(char *)(uVar13 + 4 + uVar5) = cVar4 + '\x01';
        bVar8 = (byte)uVar13;
        if (uVar13 < 0x20) {
          if (cVar4 == '\0') {
            *param_1 = *param_1 | 0x80000000U >> (bVar8 & 0x1f);
          }
          puVar7 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
        }
        else {
          if (cVar4 == '\0') {
            param_1[1] = param_1[1] | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
          }
          puVar7 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
          bVar8 = bVar8 - 0x20;
        }
        *puVar7 = *puVar7 | 0x80000000U >> (bVar8 & 0x1f);
      }
      piVar2 = (int *)(param_2 + -4 + uVar12);
      *piVar2 = iVar6;
      *(int *)(iVar6 + -4 + (int)piVar2) = iVar6;
    }
    *(uint *)(param_2 + -4) = uVar12 + 1;
    *(uint *)(param_2 + -8 + uVar12) = uVar12 + 1;
  }
  else if ((int)uVar12 < iVar9) {
    param_3 = iVar9 - uVar12;
    *(uint *)(param_2 + -4) = uVar12 + 1;
    piVar2 = (int *)(param_2 + -4 + uVar12);
    uVar11 = (param_3 >> 4) - 1;
    piVar2[-1] = uVar12 + 1;
    if (0x3f < uVar11) {
      uVar11 = 0x3f;
    }
    if ((uVar13 & 1) == 0) {
      uVar12 = ((int)uVar13 >> 4) - 1;
      if (0x3f < uVar12) {
        uVar12 = 0x3f;
      }
      if (*(int *)(iVar6 + 4) == *(int *)(iVar6 + 8)) {
        if (uVar12 < 0x20) {
          pcVar1 = (char *)(uVar12 + 4 + uVar5);
          uVar12 = ~(0x80000000U >> ((byte)uVar12 & 0x1f));
          puVar7 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
          *puVar7 = *puVar7 & uVar12;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            *param_1 = *param_1 & uVar12;
          }
        }
        else {
          pcVar1 = (char *)(uVar12 + 4 + uVar5);
          uVar12 = ~(0x80000000U >> ((byte)uVar12 - 0x20 & 0x1f));
          puVar7 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
          *puVar7 = *puVar7 & uVar12;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            param_1[1] = param_1[1] & uVar12;
          }
        }
      }
      *(undefined4 *)(*(int *)(iVar6 + 8) + 4) = *(undefined4 *)(iVar6 + 4);
      *(undefined4 *)(*(int *)(iVar6 + 4) + 8) = *(undefined4 *)(iVar6 + 8);
      param_3 = param_3 + uVar13;
      uVar11 = (param_3 >> 4) - 1;
      if (0x3f < uVar11) {
        uVar11 = 0x3f;
      }
    }
    iVar6 = iVar3 + uVar11 * 8;
    piVar2[1] = *(int *)(iVar3 + 4 + uVar11 * 8);
    piVar2[2] = iVar6;
    *(int **)(iVar6 + 4) = piVar2;
    *(int **)(piVar2[1] + 8) = piVar2;
    if (piVar2[1] == piVar2[2]) {
      cVar4 = *(char *)(uVar11 + 4 + uVar5);
      *(char *)(uVar11 + 4 + uVar5) = cVar4 + '\x01';
      bVar8 = (byte)uVar11;
      if (uVar11 < 0x20) {
        if (cVar4 == '\0') {
          *param_1 = *param_1 | 0x80000000U >> (bVar8 & 0x1f);
        }
        puVar7 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
      }
      else {
        if (cVar4 == '\0') {
          param_1[1] = param_1[1] | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
        }
        puVar7 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
        bVar8 = bVar8 - 0x20;
      }
      *puVar7 = *puVar7 | 0x80000000U >> (bVar8 & 0x1f);
    }
    *piVar2 = param_3;
    *(int *)(param_3 + -4 + (int)piVar2) = param_3;
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000930b gap_routine_1000930b
 * Signature and identifiers may be inferred. Body: 1000930b-100093db
 * Decompiler message: 
 */

void gap_routine_1000930b(void)

{
  if (DAT_100e067c != (undefined4 *)0x0) {
    VirtualFree((LPVOID)(DAT_100e0670 * 0x8000 + DAT_100e067c[3]),0x8000,0x4000);
    DAT_100e067c[2] = DAT_100e067c[2] | 0x80000000U >> ((byte)DAT_100e0670 & 0x1f);
    *(undefined4 *)(DAT_100e067c[4] + 0xc4 + DAT_100e0670 * 4) = 0;
    *(char *)(DAT_100e067c[4] + 0x43) = *(char *)(DAT_100e067c[4] + 0x43) + -1;
    if (*(char *)(DAT_100e067c[4] + 0x43) == '\0') {
      DAT_100e067c[1] = DAT_100e067c[1] & 0xfffffffe;
    }
    if ((DAT_100e067c[2] == -1) && (1 < DAT_100e0680)) {
      HeapFree(DAT_100e068c,0,(LPVOID)DAT_100e067c[4]);
      FUN_1000b840(DAT_100e067c,DAT_100e067c + 5,
                   (DAT_100e0680 * 0x14 - (int)DAT_100e067c) + -0x14 + DAT_100e0684);
      DAT_100e0680 = DAT_100e0680 + -1;
    }
    DAT_100e067c = (undefined4 *)0x0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100093dc FUN_100093dc
 * Signature and identifiers may be inferred. Body: 100093dc-1000970a
 * Decompiler message: 
 */

undefined4 FUN_100093dc(void)

{
  LPVOID lp;
  BOOL BVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  int *piVar11;
  bool bVar12;
  int local_140 [64];
  uint *local_40;
  uint *local_3c;
  uint *local_38;
  int local_34;
  uint local_30;
  uint *local_2c;
  uint local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  int local_14;
  uint *local_10;
  int local_c;
  int *local_8;
  
  BVar1 = IsBadWritePtr(DAT_100e0684,DAT_100e0680 * 0x14);
  if (BVar1 == 0) {
    local_24 = 0;
    puVar8 = DAT_100e0684;
    if (0 < DAT_100e0680) {
      do {
        lp = (LPVOID)puVar8[4];
        local_3c = puVar8;
        BVar1 = IsBadWritePtr(lp,0x41c4);
        if (BVar1 != 0) {
          return 0xfffffffe;
        }
        local_10 = (uint *)puVar8[3];
        local_30 = 0;
        local_2c = (uint *)((int)lp + 0x144);
        local_18 = puVar8[2];
        puVar9 = (uint *)((int)lp + 0xc4);
        local_1c = 0;
        local_34 = 0;
        do {
          local_28 = 0;
          local_20 = 0;
          local_8 = (int *)0x0;
          bVar12 = -1 < (int)local_18;
          piVar11 = local_140;
          local_40 = puVar9;
          for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
            *piVar11 = 0;
            piVar11 = piVar11 + 1;
          }
          if (bVar12) {
            BVar1 = IsBadWritePtr(local_10,0x8000);
            if (BVar1 != 0) {
              return 0xfffffffc;
            }
            iVar5 = 0;
            puVar8 = local_10 + 0x3ff;
            do {
              puVar9 = puVar8 + -0x3fc;
              if ((puVar8[-0x3fd] != 0xffffffff) || (*puVar8 != 0xffffffff)) {
                return 0xfffffffb;
              }
              do {
                uVar4 = *puVar9;
                if ((uVar4 & 1) == 0) {
                  iVar3 = ((int)uVar4 >> 4) + -1;
                  if (0x3f < iVar3) {
                    iVar3 = 0x3f;
                  }
                  local_140[iVar3] = local_140[iVar3] + 1;
                  uVar6 = uVar4;
                }
                else {
                  if (0x400 < (int)(uVar4 - 1)) {
                    return 0xfffffffa;
                  }
                  local_8 = (int *)((int)local_8 + 1);
                  uVar6 = uVar4 - 1;
                }
                if ((((int)uVar6 < 0x10) || ((uVar6 & 0xf) != 0)) || (0xff0 < (int)uVar6)) {
                  return 0xfffffff9;
                }
                puVar10 = (uint *)((uVar6 - 4) + (int)puVar9);
                puVar9 = (uint *)(uVar6 + (int)puVar9);
                if (*puVar10 != uVar4) {
                  return 0xfffffff8;
                }
              } while (puVar9 < puVar8);
              if (puVar9 != puVar8) {
                return 0xfffffff8;
              }
              puVar8 = puVar8 + 0x400;
              iVar5 = iVar5 + 1;
            } while (iVar5 < 8);
            if ((int *)*local_2c != local_8) {
              return 0xfffffff7;
            }
            local_c = 0;
            local_8 = local_140;
            puVar10 = local_2c;
            do {
              local_14 = 0;
              puVar8 = (uint *)puVar10[1];
              local_38 = puVar10;
              if ((uint *)puVar10[1] != puVar10) {
                do {
                  puVar9 = puVar8;
                  if (local_14 == *local_8) break;
                  if ((puVar9 < local_10) || (local_10 + 0x2000 <= puVar9)) {
                    return 0xfffffff6;
                  }
                  puVar7 = (uint *)(((uint)puVar9 & 0xfffff000) + 0xc);
                  puVar8 = (uint *)(((uint)puVar9 & 0xfffff000) + 0xffc);
                  if (puVar7 == puVar8) {
                    return 0xfffffff5;
                  }
                  do {
                    if (puVar7 == puVar9) break;
                    puVar7 = (uint *)((int)puVar7 + (*puVar7 & 0xfffffffe));
                  } while (puVar7 != puVar8);
                  if (puVar7 == puVar8) {
                    return 0xfffffff5;
                  }
                  iVar5 = ((int)*puVar9 >> 4) + -1;
                  if (0x3f < iVar5) {
                    iVar5 = 0x3f;
                  }
                  if (iVar5 != local_c) {
                    return 0xfffffff4;
                  }
                  if ((uint *)puVar9[2] != local_38) {
                    return 0xfffffff3;
                  }
                  local_14 = local_14 + 1;
                  puVar8 = (uint *)puVar9[1];
                  local_38 = puVar9;
                } while ((uint *)puVar9[1] != puVar10);
                if (local_14 != 0) {
                  if (local_c < 0x20) {
                    uVar4 = 0x80000000 >> ((byte)local_c & 0x1f);
                    local_28 = local_28 | uVar4;
                    local_30 = local_30 | uVar4;
                  }
                  else {
                    uVar4 = 0x80000000 >> ((byte)local_c - 0x20 & 0x1f);
                    local_20 = local_20 | uVar4;
                    local_1c = local_1c | uVar4;
                  }
                }
              }
              if (((uint *)local_38[1] != puVar10) || (local_14 != *local_8)) {
                return 0xfffffff2;
              }
              if ((uint *)puVar10[2] != local_38) {
                return 0xfffffff1;
              }
              local_c = local_c + 1;
              local_8 = local_8 + 1;
              puVar8 = local_3c;
              puVar9 = local_40;
              puVar10 = puVar10 + 2;
            } while (local_c < 0x40);
          }
          if ((local_28 != puVar9[-0x20]) || (local_20 != *puVar9)) {
            return 0xfffffff0;
          }
          local_10 = local_10 + 0x2000;
          local_2c = local_2c + 0x81;
          local_18 = local_18 << 1;
          local_34 = local_34 + 1;
          puVar9 = puVar9 + 1;
        } while (local_34 < 0x20);
        if ((local_30 != *puVar8) || (local_1c != puVar8[1])) {
          return 0xffffffef;
        }
        puVar8 = puVar8 + 5;
        local_24 = local_24 + 1;
        local_40 = puVar9;
      } while (local_24 < DAT_100e0680);
    }
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009711 gap_routine_10009711
 * Signature and identifiers may be inferred. Body: 10009711-1000972c
 * Decompiler message: 
 */

undefined4 gap_routine_10009711(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 0xfU & 0xfffffff0;
  if (uVar1 < 0x781) {
    DAT_10020904 = uVar1;
    return 1;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000972d FUN_1000972d
 * Signature and identifiers may be inferred. Body: 1000972d-10009870
 * Decompiler message: 
 */

undefined ** FUN_1000972d(void)

{
  bool bVar1;
  int *lpAddress;
  LPVOID pvVar2;
  undefined **ppuVar3;
  int iVar4;
  undefined **lpMem;
  
  if (DAT_1001e8f0 == -1) {
    lpMem = &PTR_LOOP_1001e8e0;
  }
  else {
    lpMem = HeapAlloc(DAT_100e068c,0,0x2020);
    if (lpMem == (undefined **)0x0) {
      return (undefined **)0x0;
    }
  }
  lpAddress = VirtualAlloc((LPVOID)0x0,0x400000,0x2000,4);
  if (lpAddress != (int *)0x0) {
    pvVar2 = VirtualAlloc(lpAddress,0x10000,0x1000,4);
    if (pvVar2 != (LPVOID)0x0) {
      if (lpMem == &PTR_LOOP_1001e8e0) {
        if (PTR_LOOP_1001e8e0 == (undefined *)0x0) {
          PTR_LOOP_1001e8e0 = (undefined *)&PTR_LOOP_1001e8e0;
        }
        if (PTR_LOOP_1001e8e4 == (undefined *)0x0) {
          PTR_LOOP_1001e8e4 = (undefined *)&PTR_LOOP_1001e8e0;
        }
      }
      else {
        *lpMem = (undefined *)&PTR_LOOP_1001e8e0;
        lpMem[1] = PTR_LOOP_1001e8e4;
        PTR_LOOP_1001e8e4 = (undefined *)lpMem;
        *(undefined ***)lpMem[1] = lpMem;
      }
      lpMem[5] = (undefined *)(lpAddress + 0x100000);
      ppuVar3 = lpMem + 6;
      lpMem[3] = (undefined *)(lpMem + 0x26);
      lpMem[4] = (undefined *)lpAddress;
      lpMem[2] = (undefined *)ppuVar3;
      iVar4 = 0;
      do {
        bVar1 = 0xf < iVar4;
        iVar4 = iVar4 + 1;
        *ppuVar3 = (undefined *)((bVar1 - 1 & 0xf1) - 1);
        ppuVar3[1] = (undefined *)0xf1;
        ppuVar3 = ppuVar3 + 2;
      } while (iVar4 < 0x400);
      _memset(lpAddress,0,0x10000);
      for (; lpAddress < lpMem[4] + 0x10000; lpAddress = lpAddress + 0x400) {
        *(undefined1 *)(lpAddress + 0x3e) = 0xff;
        *lpAddress = (int)(lpAddress + 2);
        lpAddress[1] = 0xf0;
      }
      return lpMem;
    }
    VirtualFree(lpAddress,0,0x8000);
  }
  if (lpMem != &PTR_LOOP_1001e8e0) {
    HeapFree(DAT_100e068c,0,lpMem);
  }
  return (undefined **)0x0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009871 FUN_10009871
 * Signature and identifiers may be inferred. Body: 10009871-100098c6
 * Decompiler message: 
 */

void __cdecl FUN_10009871(undefined **param_1)

{
  VirtualFree(param_1[4],0,0x8000);
  if ((undefined **)PTR_LOOP_10020900 == param_1) {
    PTR_LOOP_10020900 = param_1[1];
  }
  if (param_1 != &PTR_LOOP_1001e8e0) {
    *(undefined **)param_1[1] = *param_1;
    *(undefined **)(*param_1 + 4) = param_1[1];
    HeapFree(DAT_100e068c,0,param_1);
    return;
  }
  DAT_1001e8f0 = 0xffffffff;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100098c7 FUN_100098c7
 * Signature and identifiers may be inferred. Body: 100098c7-10009988
 * Decompiler message: 
 */

void __cdecl FUN_100098c7(int param_1)

{
  BOOL BVar1;
  undefined **ppuVar2;
  int iVar3;
  undefined **ppuVar4;
  undefined **ppuVar5;
  int local_8;
  
  ppuVar4 = (undefined **)PTR_LOOP_1001e8e4;
  do {
    ppuVar5 = ppuVar4;
    if (ppuVar4[4] != (undefined *)0xffffffff) {
      local_8 = 0;
      ppuVar5 = ppuVar4 + 0x804;
      iVar3 = 0x3ff000;
      do {
        if (*ppuVar5 == (undefined *)0xf0) {
          BVar1 = VirtualFree(ppuVar4[4] + iVar3,0x1000,0x4000);
          if (BVar1 != 0) {
            *ppuVar5 = (undefined *)0xffffffff;
            DAT_100deb68 = DAT_100deb68 + -1;
            if (((undefined **)ppuVar4[3] == (undefined **)0x0) || (ppuVar5 < ppuVar4[3])) {
              ppuVar4[3] = (undefined *)ppuVar5;
            }
            local_8 = local_8 + 1;
            param_1 = param_1 + -1;
            if (param_1 == 0) break;
          }
        }
        iVar3 = iVar3 + -0x1000;
        ppuVar5 = ppuVar5 + -2;
      } while (-1 < iVar3);
      ppuVar5 = (undefined **)ppuVar4[1];
      if ((local_8 != 0) && (ppuVar4[6] == (undefined *)0xffffffff)) {
        ppuVar2 = ppuVar4 + 8;
        iVar3 = 1;
        do {
          if (*ppuVar2 != (undefined *)0xffffffff) break;
          iVar3 = iVar3 + 1;
          ppuVar2 = ppuVar2 + 2;
        } while (iVar3 < 0x400);
        if (iVar3 == 0x400) {
          FUN_10009871(ppuVar4);
        }
      }
    }
    if ((ppuVar5 == (undefined **)PTR_LOOP_1001e8e4) || (ppuVar4 = ppuVar5, param_1 < 1)) {
      return;
    }
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009989 FUN_10009989
 * Signature and identifiers may be inferred. Body: 10009989-100099df
 * Decompiler message: 
 */

int __cdecl FUN_10009989(undefined *param_1,undefined4 *param_2,uint *param_3)

{
  undefined **ppuVar1;
  uint uVar2;
  
  ppuVar1 = &PTR_LOOP_1001e8e0;
  while ((param_1 <= ppuVar1[4] || (ppuVar1[5] <= param_1))) {
    ppuVar1 = (undefined **)*ppuVar1;
    if (ppuVar1 == &PTR_LOOP_1001e8e0) {
      return 0;
    }
  }
  if (((uint)param_1 & 0xf) != 0) {
    return 0;
  }
  if (((uint)param_1 & 0xfff) < 0x100) {
    return 0;
  }
  *param_2 = ppuVar1;
  uVar2 = (uint)param_1 & 0xfffff000;
  *param_3 = uVar2;
  return ((int)(param_1 + (-0x100 - uVar2)) >> 4) + 8 + uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100099e0 FUN_100099e0
 * Signature and identifiers may be inferred. Body: 100099e0-10009a24
 * Decompiler message: 
 */

void __cdecl FUN_100099e0(int param_1,int param_2,byte *param_3)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 0x18 + (param_2 - *(int *)(param_1 + 0x10) >> 0xc) * 8);
  *piVar1 = *piVar1 + (uint)*param_3;
  *param_3 = 0;
  piVar1[1] = 0xf1;
  if ((*piVar1 == 0xf0) && (DAT_100deb68 = DAT_100deb68 + 1, DAT_100deb68 == 0x20)) {
    FUN_100098c7(0x10);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009a25 FUN_10009a25
 * Signature and identifiers may be inferred. Body: 10009a25-10009c2c
 * Decompiler message: 
 */

/* WARNING: Type propagation algorithm not settling */

int * __cdecl FUN_10009a25(uint param_1)

{
  uint *puVar1;
  undefined **ppuVar2;
  undefined *puVar3;
  int *piVar4;
  int *piVar5;
  undefined **ppuVar6;
  int *piVar7;
  uint *puVar8;
  undefined **ppuVar9;
  int local_8;
  
  piVar7 = (int *)PTR_LOOP_10020900;
  do {
    if (piVar7[4] != -1) {
      puVar8 = (uint *)piVar7[2];
      piVar4 = (int *)(((int)puVar8 + (-0x18 - (int)piVar7) >> 3) * 0x1000 + piVar7[4]);
      if (puVar8 < piVar7 + 0x806) {
        do {
          if (((int)param_1 <= (int)*puVar8) && (param_1 < puVar8[1])) {
            piVar5 = (int *)FUN_10009c2d(piVar4,*puVar8,param_1);
            if (piVar5 != (int *)0x0) goto LAB_10009af0;
            puVar8[1] = param_1;
          }
          puVar8 = puVar8 + 2;
          piVar4 = piVar4 + 0x400;
        } while (puVar8 < piVar7 + 0x806);
      }
      puVar1 = (uint *)piVar7[2];
      piVar4 = (int *)piVar7[4];
      for (puVar8 = (uint *)(piVar7 + 6); puVar8 < puVar1; puVar8 = puVar8 + 2) {
        if (((int)param_1 <= (int)*puVar8) && (param_1 < puVar8[1])) {
          piVar5 = (int *)FUN_10009c2d(piVar4,*puVar8,param_1);
          if (piVar5 != (int *)0x0) {
LAB_10009af0:
            PTR_LOOP_10020900 = (undefined *)piVar7;
            *puVar8 = *puVar8 - param_1;
            piVar7[2] = (int)puVar8;
            return piVar5;
          }
          puVar8[1] = param_1;
        }
        piVar4 = piVar4 + 0x400;
      }
    }
    piVar7 = (int *)*piVar7;
    if (piVar7 == (int *)PTR_LOOP_10020900) {
      ppuVar9 = &PTR_LOOP_1001e8e0;
      while ((ppuVar9[4] == (undefined *)0xffffffff || (ppuVar9[3] == (undefined *)0x0))) {
        ppuVar9 = (undefined **)*ppuVar9;
        if (ppuVar9 == &PTR_LOOP_1001e8e0) {
          ppuVar9 = FUN_1000972d();
          if (ppuVar9 == (undefined **)0x0) {
            return (int *)0x0;
          }
          piVar7 = (int *)ppuVar9[4];
          *(char *)(piVar7 + 2) = (char)param_1;
          PTR_LOOP_10020900 = (undefined *)ppuVar9;
          *piVar7 = (int)piVar7 + param_1 + 8;
          piVar7[1] = 0xf0 - param_1;
          ppuVar9[6] = ppuVar9[6] + -(param_1 & 0xff);
          return piVar7 + 0x40;
        }
      }
      ppuVar2 = (undefined **)ppuVar9[3];
      local_8 = 0;
      piVar7 = (int *)(ppuVar9[4] + ((int)ppuVar2 + (-0x18 - (int)ppuVar9) >> 3) * 0x1000);
      puVar3 = *ppuVar2;
      ppuVar6 = ppuVar2;
      for (; (puVar3 == (undefined *)0xffffffff && (local_8 < 0x10)); local_8 = local_8 + 1) {
        ppuVar6 = ppuVar6 + 2;
        puVar3 = *ppuVar6;
      }
      piVar4 = VirtualAlloc(piVar7,local_8 << 0xc,0x1000,4);
      if (piVar4 != piVar7) {
        return (int *)0x0;
      }
      _memset(piVar7,local_8 << 0xc,0);
      ppuVar6 = ppuVar2;
      if (0 < local_8) {
        piVar4 = piVar7 + 1;
        do {
          *(undefined1 *)(piVar4 + 0x3d) = 0xff;
          piVar4[-1] = (int)(piVar4 + 1);
          *piVar4 = 0xf0;
          *ppuVar6 = (undefined *)0xf0;
          ppuVar6[1] = (undefined *)0xf1;
          piVar4 = piVar4 + 0x400;
          ppuVar6 = ppuVar6 + 2;
          local_8 = local_8 + -1;
        } while (local_8 != 0);
      }
      for (; (ppuVar6 < ppuVar9 + 0x806 && (*ppuVar6 != (undefined *)0xffffffff));
          ppuVar6 = ppuVar6 + 2) {
      }
      PTR_LOOP_10020900 = (undefined *)ppuVar9;
      ppuVar9[3] = (undefined *)(-(uint)(ppuVar6 < ppuVar9 + 0x806) & (uint)ppuVar6);
      *(char *)(piVar7 + 2) = (char)param_1;
      ppuVar9[2] = (undefined *)ppuVar2;
      *ppuVar2 = *ppuVar2 + -param_1;
      piVar7[1] = piVar7[1] - param_1;
      *piVar7 = (int)piVar7 + param_1 + 8;
      return piVar7 + 0x40;
    }
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009c2d FUN_10009c2d
 * Signature and identifiers may be inferred. Body: 10009c2d-10009d50
 * Decompiler message: 
 */

int __cdecl FUN_10009c2d(int *param_1,uint param_2,uint param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  byte bVar3;
  byte *pbVar4;
  uint uVar5;
  byte *pbVar6;
  
  pbVar2 = (byte *)*param_1;
  pbVar1 = (byte *)(param_1 + 0x3e);
  bVar3 = (byte)param_3;
  if ((uint)param_1[1] < param_3) {
    pbVar6 = pbVar2;
    if (pbVar2[param_1[1]] != 0) {
      pbVar6 = pbVar2 + param_1[1];
    }
    while( true ) {
      while( true ) {
        if (pbVar1 <= pbVar6 + param_3) {
          pbVar6 = (byte *)(param_1 + 2);
          while( true ) {
            while( true ) {
              if (pbVar2 <= pbVar6) {
                return 0;
              }
              if (pbVar1 <= pbVar6 + param_3) {
                return 0;
              }
              if (*pbVar6 == 0) break;
              pbVar6 = pbVar6 + *pbVar6;
            }
            uVar5 = 1;
            pbVar4 = pbVar6;
            while (pbVar4 = pbVar4 + 1, *pbVar4 == 0) {
              uVar5 = uVar5 + 1;
            }
            if (param_3 <= uVar5) break;
            param_2 = param_2 - uVar5;
            pbVar6 = pbVar4;
            if (param_2 < param_3) {
              return 0;
            }
          }
          if (pbVar6 + param_3 < pbVar1) {
            *param_1 = (int)(pbVar6 + param_3);
            param_1[1] = uVar5 - param_3;
          }
          else {
            param_1[1] = 0;
            *param_1 = (int)(param_1 + 2);
          }
          *pbVar6 = bVar3;
          pbVar2 = pbVar6 + 8;
          goto LAB_10009d40;
        }
        if (*pbVar6 == 0) break;
        pbVar6 = pbVar6 + *pbVar6;
      }
      uVar5 = 1;
      pbVar4 = pbVar6;
      while (pbVar4 = pbVar4 + 1, *pbVar4 == 0) {
        uVar5 = uVar5 + 1;
      }
      if (param_3 <= uVar5) break;
      if (pbVar6 == pbVar2) {
        param_1[1] = uVar5;
        pbVar6 = pbVar4;
      }
      else {
        param_2 = param_2 - uVar5;
        pbVar6 = pbVar4;
        if (param_2 < param_3) {
          return 0;
        }
      }
    }
    if (pbVar6 + param_3 < pbVar1) {
      *param_1 = (int)(pbVar6 + param_3);
      param_1[1] = uVar5 - param_3;
    }
    else {
      param_1[1] = 0;
      *param_1 = (int)(param_1 + 2);
    }
    *pbVar6 = bVar3;
    pbVar2 = pbVar6 + 8;
  }
  else {
    *pbVar2 = bVar3;
    if (pbVar2 + param_3 < pbVar1) {
      *param_1 = *param_1 + param_3;
      param_1[1] = param_1[1] - param_3;
    }
    else {
      param_1[1] = 0;
      *param_1 = (int)(param_1 + 2);
    }
    pbVar2 = pbVar2 + 8;
  }
LAB_10009d40:
  return (int)pbVar2 * 0x10 + (int)param_1 * -0xf;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009d51 FUN_10009d51
 * Signature and identifiers may be inferred. Body: 10009d51-10009df9
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10009d51(int param_1,int *param_2,byte *param_3,uint param_4)

{
  byte *pbVar1;
  int *piVar2;
  byte bVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  
  uVar6 = (uint)*param_3;
  piVar2 = (int *)(param_1 + 0x18 + ((int)param_2 - *(int *)(param_1 + 0x10) >> 0xc) * 8);
  if (param_4 < uVar6) {
    *param_3 = (byte)param_4;
    *piVar2 = *piVar2 + (uVar6 - param_4);
    piVar2[1] = 0xf1;
  }
  else {
    if (param_4 <= uVar6) {
      return 0;
    }
    pbVar1 = param_3 + param_4;
    if (param_2 + 0x3e < pbVar1) {
      return 0;
    }
    for (pbVar4 = param_3 + uVar6; (pbVar4 < pbVar1 && (*pbVar4 == 0)); pbVar4 = pbVar4 + 1) {
    }
    if (pbVar4 != pbVar1) {
      return 0;
    }
    *param_3 = (byte)param_4;
    if ((param_3 <= (byte *)*param_2) && ((byte *)*param_2 < pbVar1)) {
      if (pbVar1 < param_2 + 0x3e) {
        iVar5 = 0;
        *param_2 = (int)pbVar1;
        bVar3 = *pbVar1;
        while (bVar3 == 0) {
          iVar5 = iVar5 + 1;
          bVar3 = pbVar1[iVar5];
        }
        param_2[1] = iVar5;
      }
      else {
        param_2[1] = 0;
        *param_2 = (int)(param_2 + 2);
      }
    }
    *piVar2 = *piVar2 + (uVar6 - param_4);
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009dfa FUN_10009dfa
 * Signature and identifiers may be inferred. Body: 10009dfa-10009f57
 * Decompiler message: 
 */

int FUN_10009dfa(void)

{
  byte *pbVar1;
  byte bVar2;
  undefined **ppuVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  undefined **local_24;
  int local_20;
  int local_1c;
  undefined *local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_20 = 0;
  local_24 = &PTR_LOOP_1001e8e0;
  do {
    if ((undefined **)PTR_LOOP_10020900 == local_24) {
      local_20 = local_20 + 1;
    }
    piVar6 = (int *)local_24[4];
    if (piVar6 != (int *)0xffffffff) {
      local_1c = 0;
      local_10 = 0;
      ppuVar3 = local_24 + 6;
      piVar7 = piVar6 + 2;
      do {
        if (*ppuVar3 == (undefined *)0xffffffff) {
          if ((local_10 == 0) && ((undefined **)local_24[3] != ppuVar3)) {
            return -1;
          }
          local_10 = local_10 + 1;
        }
        else {
          if (piVar7 + 0x3c <= (int *)*piVar6) {
            return -2;
          }
          if ((char)piVar7[0x3c] != -1) {
            return -3;
          }
          local_c = 0;
          local_14 = (undefined *)0x0;
          local_8 = 0;
          iVar4 = 0;
          do {
            pbVar1 = (byte *)((int)piVar7 + iVar4);
            if (pbVar1 == (byte *)*piVar6) {
              local_c = local_c + 1;
            }
            if (*pbVar1 == 0) {
              local_14 = local_14 + 1;
              local_8 = local_8 + 1;
              iVar5 = iVar4 + 1;
            }
            else {
              if ((int)ppuVar3[1] <= local_8) {
                return -4;
              }
              if (local_c == 1) {
                if (local_8 < piVar7[-1]) {
                  return -5;
                }
                local_c = 2;
              }
              local_8 = 0;
              bVar2 = *pbVar1;
              iVar5 = iVar4;
              while (iVar5 = iVar5 + 1, iVar5 < (int)((uint)bVar2 + iVar4)) {
                if (*(char *)((int)piVar7 + iVar5) != '\0') {
                  return -6;
                }
                bVar2 = *(byte *)(iVar4 + 8 + (int)piVar6);
              }
            }
            iVar4 = iVar5;
          } while (iVar5 < 0xf0);
          if (local_14 != *ppuVar3) {
            return -7;
          }
          if (local_c == 0) {
            return -8;
          }
        }
        local_1c = local_1c + 1;
        ppuVar3 = ppuVar3 + 2;
        piVar6 = piVar6 + 0x400;
        piVar7 = piVar7 + 0x400;
      } while (local_1c < 0x400);
    }
    local_24 = (undefined **)*local_24;
    if (local_24 == &PTR_LOOP_1001e8e0) {
      return (-(uint)(local_20 != 0) & 9) - 9;
    }
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009f58 FUN_10009f58
 * Signature and identifiers may be inferred. Body: 10009f58-10009f80
 * Decompiler message: 
 */

void FUN_10009f58(void)

{
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002094c);
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002093c);
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002092c);
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002090c);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009f81 FUN_10009f81
 * Signature and identifiers may be inferred. Body: 10009f81-10009fec
 * Decompiler message: 
 */

void FUN_10009f81(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_10020908;
  do {
    if (((((LPCRITICAL_SECTION)*ppuVar1 != (LPCRITICAL_SECTION)0x0) &&
         (ppuVar1 != &PTR_DAT_1002094c)) && (ppuVar1 != &PTR_DAT_1002093c)) &&
       ((ppuVar1 != &PTR_DAT_1002092c && (ppuVar1 != &PTR_DAT_1002090c)))) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*ppuVar1);
      FUN_100073e0(*ppuVar1);
    }
    ppuVar1 = ppuVar1 + 1;
  } while ((int)ppuVar1 < 0x100209c8);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002092c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002093c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002094c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002090c);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009fed FUN_10009fed
 * Signature and identifiers may be inferred. Body: 10009fed-1000a04d
 * Decompiler message: 
 */

void __cdecl FUN_10009fed(int param_1)

{
  int *piVar1;
  LPCRITICAL_SECTION lpCriticalSection;
  
  piVar1 = &DAT_10020908 + param_1;
  if ((&DAT_10020908)[param_1] == 0) {
    lpCriticalSection = _malloc(0x18);
    if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
      __amsg_exit(0x11);
    }
    FUN_10009fed(0x11);
    if (*piVar1 == 0) {
      InitializeCriticalSection(lpCriticalSection);
      *piVar1 = (int)lpCriticalSection;
    }
    else {
      FUN_100073e0((undefined *)lpCriticalSection);
    }
    FUN_1000a04e(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)*piVar1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a04e FUN_1000a04e
 * Signature and identifiers may be inferred. Body: 1000a04e-1000a062
 * Decompiler message: 
 */

void __cdecl FUN_1000a04e(int param_1)

{
  LeaveCriticalSection((LPCRITICAL_SECTION)(&DAT_10020908)[param_1]);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a07c __global_unwind2
 * Signature and identifiers may be inferred. Body: 1000a07c-1000a09b
 * Decompiler message: 
 */

/* Library Function - Single Match
    __global_unwind2
   
   Library: Visual Studio */

void __cdecl __global_unwind2(PVOID param_1)

{
  RtlUnwind(param_1,(PVOID)0x1000a094,(PEXCEPTION_RECORD)0x0,(PVOID)0x0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a09c explicit_callback_body_1000a09c
 * Signature and identifiers may be inferred. Body: 1000a09c-1000a0bd
 * Decompiler message: 
 */

undefined4
explicit_callback_body_1000a09c
          (int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if ((*(uint *)(param_1 + 4) & 6) != 0) {
    *param_4 = param_2;
    uVar1 = 3;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a0be __local_unwind2
 * Signature and identifiers may be inferred. Body: 1000a0be-1000a125
 * Decompiler message: 
 */

/* Library Function - Single Match
    __local_unwind2
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release, Visual Studio 2003 Debug, Visual
   Studio 2003 Release */

void __cdecl __local_unwind2(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  void *pvStack_1c;
  code *pcStack_18;
  undefined4 local_14;
  int iStack_10;
  
  iStack_10 = param_1;
  pcStack_18 = explicit_callback_body_1000a09c;
  pvStack_1c = ExceptionList;
  ExceptionList = &pvStack_1c;
  while( true ) {
    iVar1 = *(int *)(param_1 + 8);
    iVar2 = *(int *)(param_1 + 0xc);
    if ((iVar2 == -1) || (iVar2 == param_2)) break;
    local_14 = *(undefined4 *)(iVar1 + iVar2 * 0xc);
    *(undefined4 *)(param_1 + 0xc) = local_14;
    if (*(int *)(iVar1 + 4 + iVar2 * 0xc) == 0) {
      FUN_1000a152();
      (**(code **)(iVar1 + 8 + iVar2 * 0xc))();
    }
  }
  ExceptionList = pvStack_1c;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a149 gap_routine_1000a149
 * Signature and identifiers may be inferred. Body: 1000a149-1000a151
 * Decompiler message: 
 */

void __fastcall gap_routine_1000a149(undefined4 param_1)

{
  undefined4 in_EAX;
  undefined4 unaff_EBP;
  
  DAT_100209d0 = param_1;
  DAT_100209cc = in_EAX;
  DAT_100209d4 = unaff_EBP;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a152 FUN_1000a152
 * Signature and identifiers may be inferred. Body: 1000a152-1000a169
 * Decompiler message: 
 */

void FUN_1000a152(void)

{
  undefined4 in_EAX;
  int unaff_EBP;
  
  DAT_100209d0 = *(undefined4 *)(unaff_EBP + 8);
  DAT_100209cc = in_EAX;
  DAT_100209d4 = unaff_EBP;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a174 explicit_callback_body_1000a174
 * Signature and identifiers may be inferred. Body: 1000a174-1000a230
 * Decompiler message: 
 */

undefined4 explicit_callback_body_1000a174(int param_1,PVOID param_2,undefined4 param_3)

{
  int iVar1;
  int extraout_ECX;
  undefined1 *puVar2;
  int iVar3;
  undefined1 *puVar4;
  int iStack_c;
  undefined4 uStack_8;
  
  puVar4 = &stack0xfffffffc;
  puVar2 = &stack0xfffffffc;
  if ((*(uint *)(param_1 + 4) & 6) == 0) {
    iStack_c = param_1;
    uStack_8 = param_3;
    *(int **)((int)param_2 + -4) = &iStack_c;
    iVar1 = *(int *)((int)param_2 + 8);
    for (iVar3 = *(int *)((int)param_2 + 0xc); iVar3 != -1; iVar3 = *(int *)(iVar1 + iVar3 * 0xc)) {
      if (*(int *)(iVar1 + 4 + iVar3 * 0xc) != 0) {
        iVar1 = (**(code **)(iVar1 + 4 + iVar3 * 0xc))(puVar2,iVar3,puVar4);
        param_2 = *(PVOID *)(puVar2 + 0xc);
        if (iVar1 != 0) {
          if (iVar1 < 0) {
            return 0;
          }
          iVar1 = *(int *)((int)param_2 + 8);
          __global_unwind2(param_2);
          puVar2 = (undefined1 *)((int)param_2 + 0x10);
          __local_unwind2((int)param_2,iVar3);
          FUN_1000a152();
          *(undefined4 *)((int)param_2 + 0xc) = *(undefined4 *)(iVar1 + extraout_ECX * 4);
          (**(code **)(iVar1 + 8 + extraout_ECX * 4))();
        }
      }
      iVar1 = *(int *)((int)param_2 + 8);
    }
  }
  else {
    __local_unwind2((int)param_2,-1);
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a231 FUN_1000a231
 * Signature and identifiers may be inferred. Body: 1000a231-1000a24b
 * Decompiler message: 
 */

void FUN_1000a231(int param_1)

{
  __local_unwind2(*(int *)(param_1 + 0x18),*(int *)(param_1 + 0x1c));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a24c FUN_1000a24c
 * Signature and identifiers may be inferred. Body: 1000a24c-1000a278
 * Decompiler message: 
 */

void FUN_1000a24c(void)

{
  if (PTR_FUN_1001e8ac != (undefined *)0x0) {
    (*(code *)PTR_FUN_1001e8ac)();
  }
  FUN_1000a370((undefined4 *)&DAT_1001c208,(undefined4 *)&DAT_1001c418);
  FUN_1000a370((undefined4 *)&DAT_1001c000,(undefined4 *)&DAT_1001c104);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a279 gap_routine_1000a279
 * Signature and identifiers may be inferred. Body: 1000a279-1000a289
 * Decompiler message: 
 */

void gap_routine_1000a279(UINT param_1)

{
  FUN_1000a2b9(param_1,0,0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a28a __exit
 * Signature and identifiers may be inferred. Body: 1000a28a-1000a29a
 * Decompiler message: 
 */

/* Library Function - Single Match
    __exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __exit(int _Code)

{
  FUN_1000a2b9(_Code,1,0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a29b FUN_1000a29b
 * Signature and identifiers may be inferred. Body: 1000a29b-1000a2a9
 * Decompiler message: 
 */

void FUN_1000a29b(void)

{
  FUN_1000a2b9(0,0,1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a2aa gap_routine_1000a2aa
 * Signature and identifiers may be inferred. Body: 1000a2aa-1000a2b8
 * Decompiler message: 
 */

void gap_routine_1000a2aa(void)

{
  FUN_1000a2b9(0,1,1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a2b9 FUN_1000a2b9
 * Signature and identifiers may be inferred. Body: 1000a2b9-1000a35b
 * Decompiler message: 
 */

void __cdecl FUN_1000a2b9(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  UINT uExitCode;
  
  FUN_1000a35e();
  if (DAT_100dec10 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_100dec0c = 1;
  DAT_100dec08 = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_100e0658 != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_100e0654 - 4), DAT_100e0658 <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_100e0658 <= puVar1);
    }
    FUN_1000a370((undefined4 *)&DAT_1001c51c,(undefined4 *)&DAT_1001c724);
  }
  FUN_1000a370((undefined4 *)&DAT_1001c828,(undefined4 *)&DAT_1001c92c);
  if (param_3 == 0) {
    DAT_100dec10 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  FUN_1000a367();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a35e FUN_1000a35e
 * Signature and identifiers may be inferred. Body: 1000a35e-1000a366
 * Decompiler message: 
 */

void FUN_1000a35e(void)

{
  FUN_10009fed(0xd);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a367 FUN_1000a367
 * Signature and identifiers may be inferred. Body: 1000a367-1000a36f
 * Decompiler message: 
 */

void FUN_1000a367(void)

{
  FUN_1000a04e(0xd);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a370 FUN_1000a370
 * Signature and identifiers may be inferred. Body: 1000a370-1000a389
 * Decompiler message: 
 */

void __cdecl FUN_1000a370(undefined4 *param_1,undefined4 *param_2)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    if ((code *)*param_1 != (code *)0x0) {
      (*(code *)*param_1)();
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a38a FUN_1000a38a
 * Signature and identifiers may be inferred. Body: 1000a38a-1000a3dd
 * Decompiler message: 
 */

undefined4 FUN_1000a38a(void)

{
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  FUN_10009f58();
  DAT_100209d8 = TlsAlloc();
  if (DAT_100209d8 != 0xffffffff) {
    lpTlsValue = (DWORD *)FUN_1000c63f(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_100209d8,lpTlsValue);
      if (BVar1 != 0) {
        FUN_1000a3fc((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        return 1;
      }
    }
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a3de FUN_1000a3de
 * Signature and identifiers may be inferred. Body: 1000a3de-1000a3fb
 * Decompiler message: 
 */

void FUN_1000a3de(void)

{
  FUN_10009f81();
  if (DAT_100209d8 != 0xffffffff) {
    TlsFree(DAT_100209d8);
    DAT_100209d8 = 0xffffffff;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a3fc FUN_1000a3fc
 * Signature and identifiers may be inferred. Body: 1000a3fc-1000a40e
 * Decompiler message: 
 */

void __cdecl FUN_1000a3fc(int param_1)

{
  *(undefined **)(param_1 + 0x50) = &DAT_10020f60;
  *(undefined4 *)(param_1 + 0x14) = 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a40f FUN_1000a40f
 * Signature and identifiers may be inferred. Body: 1000a40f-1000a475
 * Decompiler message: 
 */

DWORD * FUN_1000a40f(void)

{
  DWORD dwErrCode;
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  dwErrCode = GetLastError();
  lpTlsValue = TlsGetValue(DAT_100209d8);
  if (lpTlsValue == (DWORD *)0x0) {
    lpTlsValue = (DWORD *)FUN_1000c63f(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_100209d8,lpTlsValue);
      if (BVar1 != 0) {
        FUN_1000a3fc((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        goto LAB_1000a46a;
      }
    }
    __amsg_exit(0x10);
  }
LAB_1000a46a:
  SetLastError(dwErrCode);
  return lpTlsValue;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a476 FUN_1000a476
 * Signature and identifiers may be inferred. Body: 1000a476-1000a515
 * Decompiler message: 
 */

void __cdecl FUN_1000a476(undefined *param_1)

{
  if (DAT_100209d8 != 0xffffffff) {
    if ((param_1 != (undefined *)0x0) ||
       (param_1 = TlsGetValue(DAT_100209d8), param_1 != (undefined *)0x0)) {
      if (*(undefined **)(param_1 + 0x24) != (undefined *)0x0) {
        FUN_100073e0(*(undefined **)(param_1 + 0x24));
      }
      if (*(undefined **)(param_1 + 0x28) != (undefined *)0x0) {
        FUN_100073e0(*(undefined **)(param_1 + 0x28));
      }
      if (*(undefined **)(param_1 + 0x30) != (undefined *)0x0) {
        FUN_100073e0(*(undefined **)(param_1 + 0x30));
      }
      if (*(undefined **)(param_1 + 0x38) != (undefined *)0x0) {
        FUN_100073e0(*(undefined **)(param_1 + 0x38));
      }
      if (*(undefined **)(param_1 + 0x40) != (undefined *)0x0) {
        FUN_100073e0(*(undefined **)(param_1 + 0x40));
      }
      if (*(undefined **)(param_1 + 0x44) != (undefined *)0x0) {
        FUN_100073e0(*(undefined **)(param_1 + 0x44));
      }
      if (*(undefined **)(param_1 + 0x50) != &DAT_10020f60) {
        FUN_100073e0(*(undefined **)(param_1 + 0x50));
      }
      FUN_100073e0(param_1);
    }
    TlsSetValue(DAT_100209d8,(LPVOID)0x0);
    return;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a516 KERNEL32.DLL::GetCurrentThreadId
 * Signature and identifiers may be inferred. Body: 1000a516-1000a51b
 * Decompiler message: 
 */

DWORD GetCurrentThreadId(void)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1000a516. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetCurrentThreadId();
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a51c KERNEL32.DLL::GetCurrentThread
 * Signature and identifiers may be inferred. Body: 1000a51c-1000a521
 * Decompiler message: 
 */

HANDLE GetCurrentThread(void)

{
  HANDLE pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1000a51c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = GetCurrentThread();
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a522 FUN_1000a522
 * Signature and identifiers may be inferred. Body: 1000a522-1000a6dd
 * Decompiler message: 
 */

void FUN_1000a522(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  DWORD DVar4;
  HANDLE hFile;
  UINT *pUVar5;
  int iVar6;
  uint uVar7;
  UINT UVar8;
  UINT UVar9;
  _STARTUPINFOA local_4c;
  byte *local_8;
  
  puVar2 = _malloc(0x480);
  if (puVar2 == (undefined4 *)0x0) {
    __amsg_exit(0x1b);
  }
  DAT_100e063c = 0x20;
  DAT_100e0500 = puVar2;
  for (; puVar2 < DAT_100e0500 + 0x120; puVar2 = puVar2 + 9) {
    *(undefined1 *)(puVar2 + 1) = 0;
    *puVar2 = 0xffffffff;
    puVar2[2] = 0;
    *(undefined1 *)((int)puVar2 + 5) = 10;
  }
  GetStartupInfoA(&local_4c);
  if ((local_4c.cbReserved2 != 0) && ((UINT *)local_4c.lpReserved2 != (UINT *)0x0)) {
    UVar8 = *(UINT *)local_4c.lpReserved2;
    pUVar5 = (UINT *)((int)local_4c.lpReserved2 + 4);
    local_8 = (byte *)((int)pUVar5 + UVar8);
    if (0x7ff < (int)UVar8) {
      UVar8 = 0x800;
    }
    UVar9 = UVar8;
    if ((int)DAT_100e063c < (int)UVar8) {
      puVar2 = &DAT_100e0504;
      do {
        puVar3 = _malloc(0x480);
        UVar9 = DAT_100e063c;
        if (puVar3 == (undefined4 *)0x0) break;
        DAT_100e063c = DAT_100e063c + 0x20;
        *puVar2 = puVar3;
        puVar1 = puVar3;
        for (; puVar3 < puVar1 + 0x120; puVar3 = puVar3 + 9) {
          *(undefined1 *)(puVar3 + 1) = 0;
          *puVar3 = 0xffffffff;
          puVar3[2] = 0;
          *(undefined1 *)((int)puVar3 + 5) = 10;
          puVar1 = (undefined4 *)*puVar2;
        }
        puVar2 = puVar2 + 1;
        UVar9 = UVar8;
      } while ((int)DAT_100e063c < (int)UVar8);
    }
    uVar7 = 0;
    if (0 < (int)UVar9) {
      do {
        if (((*(HANDLE *)local_8 != (HANDLE)0xffffffff) && ((*pUVar5 & 1) != 0)) &&
           (((*pUVar5 & 8) != 0 || (DVar4 = GetFileType(*(HANDLE *)local_8), DVar4 != 0)))) {
          puVar2 = (undefined4 *)((int)(&DAT_100e0500)[(int)uVar7 >> 5] + (uVar7 & 0x1f) * 0x24);
          *puVar2 = *(undefined4 *)local_8;
          *(byte *)(puVar2 + 1) = (byte)*pUVar5;
        }
        local_8 = local_8 + 4;
        uVar7 = uVar7 + 1;
        pUVar5 = (UINT *)((int)pUVar5 + 1);
      } while ((int)uVar7 < (int)UVar9);
    }
  }
  iVar6 = 0;
  do {
    puVar2 = DAT_100e0500 + iVar6 * 9;
    if (DAT_100e0500[iVar6 * 9] == -1) {
      *(undefined1 *)(puVar2 + 1) = 0x81;
      if (iVar6 == 0) {
        DVar4 = 0xfffffff6;
      }
      else {
        DVar4 = 0xfffffff5 - (iVar6 != 1);
      }
      hFile = GetStdHandle(DVar4);
      if ((hFile != (HANDLE)0xffffffff) && (DVar4 = GetFileType(hFile), DVar4 != 0)) {
        *puVar2 = hFile;
        if ((DVar4 & 0xff) != 2) {
          if ((DVar4 & 0xff) == 3) {
            *(byte *)(puVar2 + 1) = *(byte *)(puVar2 + 1) | 8;
          }
          goto LAB_1000a6c7;
        }
      }
      *(byte *)(puVar2 + 1) = *(byte *)(puVar2 + 1) | 0x40;
    }
    else {
      *(byte *)(puVar2 + 1) = *(byte *)(puVar2 + 1) | 0x80;
    }
LAB_1000a6c7:
    iVar6 = iVar6 + 1;
    if (2 < iVar6) {
      SetHandleCount(DAT_100e063c);
      return;
    }
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a6de FUN_1000a6de
 * Signature and identifiers may be inferred. Body: 1000a6de-1000a731
 * Decompiler message: 
 */

void FUN_1000a6de(void)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uint *puVar1;
  uint uVar2;
  
  puVar1 = &DAT_100e0500;
  do {
    uVar2 = *puVar1;
    if (uVar2 != 0) {
      if (uVar2 < uVar2 + 0x480) {
        lpCriticalSection = (LPCRITICAL_SECTION)(uVar2 + 0xc);
        do {
          if (lpCriticalSection[-1].SpinCount != 0) {
            DeleteCriticalSection(lpCriticalSection);
          }
          uVar2 = uVar2 + 0x24;
          lpCriticalSection = (LPCRITICAL_SECTION)&lpCriticalSection[1].OwningThread;
        } while (uVar2 < *puVar1 + 0x480);
      }
      FUN_100073e0((undefined *)*puVar1);
      *puVar1 = 0;
    }
    puVar1 = puVar1 + 1;
  } while ((int)puVar1 < 0x100e0600);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a732 FUN_1000a732
 * Signature and identifiers may be inferred. Body: 1000a732-1000a7ea
 * Decompiler message: 
 */

void FUN_1000a732(void)

{
  char cVar1;
  size_t sVar2;
  undefined4 *puVar3;
  void *pvVar4;
  int iVar5;
  uint *puVar6;
  
  if (DAT_100e0650 == 0) {
    FUN_1000ccdc();
  }
  iVar5 = 0;
  for (puVar6 = DAT_100deb50; (char)*puVar6 != '\0'; puVar6 = (uint *)((int)puVar6 + sVar2 + 1)) {
    if ((char)*puVar6 != '=') {
      iVar5 = iVar5 + 1;
    }
    sVar2 = _strlen((char *)puVar6);
  }
  puVar3 = _malloc(iVar5 * 4 + 4);
  DAT_100debf0 = puVar3;
  if (puVar3 == (undefined4 *)0x0) {
    __amsg_exit(9);
  }
  cVar1 = (char)*DAT_100deb50;
  puVar6 = DAT_100deb50;
  while (cVar1 != '\0') {
    sVar2 = _strlen((char *)puVar6);
    if ((char)*puVar6 != '=') {
      pvVar4 = _malloc(sVar2 + 1);
      *puVar3 = pvVar4;
      if (pvVar4 == (void *)0x0) {
        __amsg_exit(9);
      }
      FUN_1000b6f0((uint *)*puVar3,puVar6);
      puVar3 = puVar3 + 1;
    }
    puVar6 = (uint *)((int)puVar6 + sVar2 + 1);
    cVar1 = (char)*puVar6;
  }
  FUN_100073e0((undefined *)DAT_100deb50);
  DAT_100deb50 = (uint *)0x0;
  *puVar3 = 0;
  DAT_100e0640 = 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a7eb FUN_1000a7eb
 * Signature and identifiers may be inferred. Body: 1000a7eb-1000a883
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000a7eb(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_c;
  int local_8;
  
  if (DAT_100e0650 == 0) {
    FUN_1000ccdc();
  }
  GetModuleFileNameA((HMODULE)0x0,&DAT_100dec14,0x104);
  _DAT_100dec00 = &DAT_100dec14;
  pbVar2 = &DAT_100dec14;
  if (*DAT_100e06a0 != 0) {
    pbVar2 = DAT_100e06a0;
  }
  FUN_1000a884(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_c);
  puVar1 = _malloc(local_c + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_1000a884(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_c);
  _DAT_100debe8 = puVar1;
  _DAT_100debe4 = local_8 + -1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a884 FUN_1000a884
 * Signature and identifiers may be inferred. Body: 1000a884-1000aa37
 * Decompiler message: 
 */

void __cdecl FUN_1000a884(byte *param_1,undefined4 *param_2,byte *param_3,int *param_4,int *param_5)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  undefined4 *puVar7;
  
  *param_5 = 0;
  *param_4 = 1;
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = param_3;
    param_2 = param_2 + 1;
  }
  if (*param_1 == 0x22) {
    while( true ) {
      bVar1 = param_1[1];
      pbVar4 = param_1 + 1;
      if ((bVar1 == 0x22) || (bVar1 == 0)) break;
      if (((*(byte *)((int)&DAT_100df080 + bVar1 + 1) & 4) != 0) &&
         (*param_5 = *param_5 + 1, param_3 != (byte *)0x0)) {
        *param_3 = *pbVar4;
        param_3 = param_3 + 1;
        pbVar4 = param_1 + 2;
      }
      *param_5 = *param_5 + 1;
      param_1 = pbVar4;
      if (param_3 != (byte *)0x0) {
        *param_3 = *pbVar4;
        param_3 = param_3 + 1;
      }
    }
    *param_5 = *param_5 + 1;
    if (param_3 != (byte *)0x0) {
      *param_3 = 0;
      param_3 = param_3 + 1;
    }
    if (*pbVar4 == 0x22) {
      pbVar4 = param_1 + 2;
    }
  }
  else {
    do {
      *param_5 = *param_5 + 1;
      if (param_3 != (byte *)0x0) {
        *param_3 = *param_1;
        param_3 = param_3 + 1;
      }
      bVar1 = *param_1;
      pbVar4 = param_1 + 1;
      if ((*(byte *)((int)&DAT_100df080 + bVar1 + 1) & 4) != 0) {
        *param_5 = *param_5 + 1;
        if (param_3 != (byte *)0x0) {
          *param_3 = *pbVar4;
          param_3 = param_3 + 1;
        }
        pbVar4 = param_1 + 2;
      }
      if (bVar1 == 0x20) break;
      if (bVar1 == 0) goto LAB_1000a92f;
      param_1 = pbVar4;
    } while (bVar1 != 9);
    if (bVar1 == 0) {
LAB_1000a92f:
      pbVar4 = pbVar4 + -1;
    }
    else if (param_3 != (byte *)0x0) {
      param_3[-1] = 0;
    }
  }
  bVar2 = false;
  puVar7 = param_2;
  while (*pbVar4 != 0) {
    for (; (*pbVar4 == 0x20 || (*pbVar4 == 9)); pbVar4 = pbVar4 + 1) {
    }
    if (*pbVar4 == 0) break;
    if (puVar7 != (undefined4 *)0x0) {
      *puVar7 = param_3;
      puVar7 = puVar7 + 1;
      param_2 = puVar7;
    }
    *param_4 = *param_4 + 1;
    while( true ) {
      bVar3 = true;
      uVar6 = 0;
      for (; *pbVar4 == 0x5c; pbVar4 = pbVar4 + 1) {
        uVar6 = uVar6 + 1;
      }
      if (*pbVar4 == 0x22) {
        pbVar5 = pbVar4;
        if ((uVar6 & 1) == 0) {
          if ((!bVar2) || (pbVar5 = pbVar4 + 1, pbVar4[1] != 0x22)) {
            bVar3 = false;
            pbVar5 = pbVar4;
          }
          bVar2 = !bVar2;
          puVar7 = param_2;
        }
        uVar6 = uVar6 >> 1;
        pbVar4 = pbVar5;
      }
      for (; uVar6 != 0; uVar6 = uVar6 - 1) {
        if (param_3 != (byte *)0x0) {
          *param_3 = 0x5c;
          param_3 = param_3 + 1;
        }
        *param_5 = *param_5 + 1;
      }
      bVar1 = *pbVar4;
      if ((bVar1 == 0) || ((!bVar2 && ((bVar1 == 0x20 || (bVar1 == 9)))))) break;
      if (bVar3) {
        if (param_3 == (byte *)0x0) {
          if ((*(byte *)((int)&DAT_100df080 + bVar1 + 1) & 4) != 0) {
            pbVar4 = pbVar4 + 1;
            *param_5 = *param_5 + 1;
          }
        }
        else {
          if ((*(byte *)((int)&DAT_100df080 + bVar1 + 1) & 4) != 0) {
            *param_3 = bVar1;
            param_3 = param_3 + 1;
            pbVar4 = pbVar4 + 1;
            *param_5 = *param_5 + 1;
          }
          *param_3 = *pbVar4;
          param_3 = param_3 + 1;
        }
        *param_5 = *param_5 + 1;
      }
      pbVar4 = pbVar4 + 1;
    }
    if (param_3 != (byte *)0x0) {
      *param_3 = 0;
      param_3 = param_3 + 1;
    }
    *param_5 = *param_5 + 1;
  }
  if (puVar7 != (undefined4 *)0x0) {
    *puVar7 = 0;
  }
  *param_4 = *param_4 + 1;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000aa38 FUN_1000aa38
 * Signature and identifiers may be inferred. Body: 1000aa38-1000ab69
 * Decompiler message: 
 */

LPSTR FUN_1000aa38(void)

{
  char cVar1;
  WCHAR WVar2;
  WCHAR *pWVar3;
  WCHAR *pWVar4;
  int iVar5;
  size_t _Size;
  LPSTR pCVar6;
  char *pcVar7;
  LPWCH lpWideCharStr;
  LPCH pCVar9;
  LPSTR local_8;
  char *pcVar8;
  
  lpWideCharStr = (LPWCH)0x0;
  pCVar9 = (LPCH)0x0;
  if (DAT_100ded18 == 0) {
    lpWideCharStr = GetEnvironmentStringsW();
    if (lpWideCharStr != (LPWCH)0x0) {
      DAT_100ded18 = 1;
LAB_1000aa8f:
      if ((lpWideCharStr == (LPWCH)0x0) &&
         (lpWideCharStr = GetEnvironmentStringsW(), lpWideCharStr == (LPWCH)0x0)) {
        return (LPSTR)0x0;
      }
      WVar2 = *lpWideCharStr;
      pWVar4 = lpWideCharStr;
      while (WVar2 != L'\0') {
        do {
          pWVar3 = pWVar4;
          pWVar4 = pWVar3 + 1;
        } while (*pWVar4 != L'\0');
        pWVar4 = pWVar3 + 2;
        WVar2 = *pWVar4;
      }
      iVar5 = ((int)pWVar4 - (int)lpWideCharStr >> 1) + 1;
      _Size = WideCharToMultiByte(0,0,lpWideCharStr,iVar5,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
      local_8 = (LPSTR)0x0;
      if (((_Size != 0) && (pCVar6 = _malloc(_Size), pCVar6 != (LPSTR)0x0)) &&
         (iVar5 = WideCharToMultiByte(0,0,lpWideCharStr,iVar5,pCVar6,_Size,(LPCSTR)0x0,(LPBOOL)0x0),
         local_8 = pCVar6, iVar5 == 0)) {
        FUN_100073e0(pCVar6);
        local_8 = (LPSTR)0x0;
      }
      FreeEnvironmentStringsW(lpWideCharStr);
      return local_8;
    }
    pCVar9 = GetEnvironmentStrings();
    if (pCVar9 == (LPCH)0x0) {
      return (LPSTR)0x0;
    }
    DAT_100ded18 = 2;
  }
  else {
    if (DAT_100ded18 == 1) goto LAB_1000aa8f;
    if (DAT_100ded18 != 2) {
      return (LPSTR)0x0;
    }
  }
  if ((pCVar9 == (LPCH)0x0) && (pCVar9 = GetEnvironmentStrings(), pCVar9 == (LPCH)0x0)) {
    return (LPSTR)0x0;
  }
  cVar1 = *pCVar9;
  pcVar7 = pCVar9;
  while (cVar1 != '\0') {
    do {
      pcVar8 = pcVar7;
      pcVar7 = pcVar8 + 1;
    } while (*pcVar7 != '\0');
    pcVar7 = pcVar8 + 2;
    cVar1 = *pcVar7;
  }
  pCVar6 = _malloc((size_t)(pcVar7 + (1 - (int)pCVar9)));
  if (pCVar6 == (LPSTR)0x0) {
    pCVar6 = (LPSTR)0x0;
  }
  else {
    FUN_1000cd00((undefined4 *)pCVar6,(undefined4 *)pCVar9,(uint)(pcVar7 + (1 - (int)pCVar9)));
  }
  FreeEnvironmentStringsA(pCVar9);
  return pCVar6;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ab6a FUN_1000ab6a
 * Signature and identifiers may be inferred. Body: 1000ab6a-1000ab6f
 * Decompiler message: 
 */

undefined4 FUN_1000ab6a(void)

{
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ab70 FUN_1000ab70
 * Signature and identifiers may be inferred. Body: 1000ab70-1000aba8
 * Decompiler message: 
 */

void FUN_1000ab70(void)

{
  if ((DAT_100deb58 == 1) || ((DAT_100deb58 == 0 && (DAT_100deb5c == 1)))) {
    FUN_1000aba9(0xfc);
    if (DAT_100ded1c != (code *)0x0) {
      (*DAT_100ded1c)();
    }
    FUN_1000aba9(0xff);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000aba9 FUN_1000aba9
 * Signature and identifiers may be inferred. Body: 1000aba9-1000acfb
 * Decompiler message: 
 */

void __cdecl FUN_1000aba9(DWORD param_1)

{
  undefined4 *puVar1;
  DWORD *pDVar2;
  DWORD DVar3;
  size_t sVar4;
  HANDLE hFile;
  int iVar5;
  uint *_Dest;
  undefined1 auStackY_1e3 [7];
  LPCVOID lpBuffer;
  LPOVERLAPPED lpOverlapped;
  uint local_1a8 [65];
  uint local_a4 [40];
  
  iVar5 = 0;
  pDVar2 = &DAT_10020a08;
  do {
    if (param_1 == *pDVar2) break;
    pDVar2 = pDVar2 + 2;
    iVar5 = iVar5 + 1;
  } while (pDVar2 < &DAT_10020a98);
  if (param_1 == (&DAT_10020a08)[iVar5 * 2]) {
    if ((DAT_100deb58 == 1) || ((DAT_100deb58 == 0 && (DAT_100deb5c == 1)))) {
      pDVar2 = &param_1;
      puVar1 = (undefined4 *)(iVar5 * 8 + 0x10020a0c);
      lpOverlapped = (LPOVERLAPPED)0x0;
      sVar4 = _strlen((char *)*puVar1);
      lpBuffer = (LPCVOID)*puVar1;
      hFile = GetStdHandle(0xfffffff4);
      WriteFile(hFile,lpBuffer,sVar4,pDVar2,lpOverlapped);
    }
    else if (param_1 != 0xfc) {
      DVar3 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_1a8,0x104);
      if (DVar3 == 0) {
        FUN_1000b6f0(local_1a8,(uint *)"<program name unknown>");
      }
      _Dest = local_1a8;
      sVar4 = _strlen((char *)local_1a8);
      if (0x3c < sVar4 + 1) {
        sVar4 = _strlen((char *)local_1a8);
        _Dest = (uint *)(auStackY_1e3 + sVar4);
        _strncpy((char *)_Dest,"...",3);
      }
      FUN_1000b6f0(local_a4,(uint *)"Runtime Error!\n\nProgram: ");
      FUN_1000b700(local_a4,_Dest);
      FUN_1000b700(local_a4,(uint *)&DAT_10019cd0);
      FUN_1000b700(local_a4,*(uint **)(iVar5 * 8 + 0x10020a0c));
      auStackY_1e3._3_4_ = 0x1000accd;
      FUN_1000d035(local_a4,"Microsoft Visual C++ Runtime Library",0x12010);
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000acfc gap_routine_1000acfc
 * Signature and identifiers may be inferred. Body: 1000acfc-1000ad2c
 * Decompiler message: 
 */

undefined4 gap_routine_1000acfc(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_10020a08;
  do {
    if (param_1 == *piVar1) break;
    piVar1 = piVar1 + 2;
    iVar2 = iVar2 + 1;
  } while (piVar1 < &DAT_10020a98);
  if (param_1 == (&DAT_10020a08)[iVar2 * 2]) {
    return *(undefined4 *)(iVar2 * 8 + 0x10020a0c);
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad2d FUN_1000ad2d
 * Signature and identifiers may be inferred. Body: 1000ad2d-1000ad3f
 * Decompiler message: 
 */

void FUN_1000ad2d(void)

{
  byte in_FPUStatusWord;
  
  FUN_1000aee5(in_FPUStatusWord);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad40 FUN_1000ad40
 * Signature and identifiers may be inferred. Body: 1000ad40-1000ad53
 * Decompiler message: 
 */

void FUN_1000ad40(void)

{
  byte in_FPUStatusWord;
  
  FUN_1000aee5(in_FPUStatusWord);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad54 FUN_1000ad54
 * Signature and identifiers may be inferred. Body: 1000ad54-1000ad88
 * Decompiler message: 
 */

uint __thiscall FUN_1000ad54(void *this,uint param_1,uint param_2)

{
  uint uVar1;
  undefined2 in_FPUControlWord;
  undefined4 local_8;
  
  local_8 = CONCAT22((short)((uint)this >> 0x10),in_FPUControlWord);
  uVar1 = FUN_1000adca(local_8);
  uVar1 = uVar1 & ~param_2 | param_1 & param_2;
  FUN_1000ae5c(uVar1);
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad89 FUN_1000ad89
 * Signature and identifiers may be inferred. Body: 1000ad89-1000ad9e
 * Decompiler message: 
 */

void __thiscall FUN_1000ad89(void *this,uint param_1,uint param_2)

{
  FUN_1000ad54(this,param_1,param_2 & 0xfff7ffff);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad9f gap_routine_1000ad9f
 * Signature and identifiers may be inferred. Body: 1000ad9f-1000adc9
 * Decompiler message: 
 */

void gap_routine_1000ad9f(void)

{
  int iVar1;
  uint *puVar2;
  int *piVar3;
  void *extraout_ECX;
  
  piVar3 = (int *)func_0x1000d56a();
  iVar1 = *piVar3;
  FUN_10007672(extraout_ECX);
  if ((iVar1 != 0) && (puVar2 = *(uint **)(iVar1 + 4), (*puVar2 & 0x10008) != 0)) {
    puVar2[8] = 0;
    puVar2[9] = 0xffff;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000adca FUN_1000adca
 * Signature and identifiers may be inferred. Body: 1000adca-1000ae5b
 * Decompiler message: 
 */

uint __cdecl FUN_1000adca(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((param_1 & 1) != 0) {
    uVar1 = 0x10;
  }
  if ((param_1 & 4) != 0) {
    uVar1 = uVar1 | 8;
  }
  if ((param_1 & 8) != 0) {
    uVar1 = uVar1 | 4;
  }
  if ((param_1 & 0x10) != 0) {
    uVar1 = uVar1 | 2;
  }
  if ((param_1 & 0x20) != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((param_1 & 2) != 0) {
    uVar1 = uVar1 | 0x80000;
  }
  uVar2 = param_1 & 0xc00;
  if (uVar2 != 0) {
    if (uVar2 == 0x400) {
      uVar1 = uVar1 | 0x100;
    }
    else if (uVar2 == 0x800) {
      uVar1 = uVar1 | 0x200;
    }
    else if (uVar2 == 0xc00) {
      uVar1 = uVar1 | 0x300;
    }
  }
  if ((param_1 & 0x300) == 0) {
    uVar1 = uVar1 | 0x20000;
  }
  else if ((param_1 & 0x300) == 0x200) {
    uVar1 = uVar1 | 0x10000;
  }
  if ((param_1 & 0x1000) != 0) {
    uVar1 = uVar1 | 0x40000;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ae5c FUN_1000ae5c
 * Signature and identifiers may be inferred. Body: 1000ae5c-1000aee4
 * Decompiler message: 
 */

uint __cdecl FUN_1000ae5c(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (uint)((param_1 & 0x10) != 0);
  if ((param_1 & 8) != 0) {
    uVar1 = uVar1 | 4;
  }
  if ((param_1 & 4) != 0) {
    uVar1 = uVar1 | 8;
  }
  if ((param_1 & 2) != 0) {
    uVar1 = uVar1 | 0x10;
  }
  if ((param_1 & 1) != 0) {
    uVar1 = uVar1 | 0x20;
  }
  if ((param_1 & 0x80000) != 0) {
    uVar1 = uVar1 | 2;
  }
  uVar2 = param_1 & 0x300;
  if (uVar2 != 0) {
    if (uVar2 == 0x100) {
      uVar1 = uVar1 | 0x400;
    }
    else if (uVar2 == 0x200) {
      uVar1 = uVar1 | 0x800;
    }
    else if (uVar2 == 0x300) {
      uVar1 = uVar1 | 0xc00;
    }
  }
  if ((param_1 & 0x30000) == 0) {
    uVar1 = uVar1 | 0x300;
  }
  else if ((param_1 & 0x30000) == 0x10000) {
    uVar1 = uVar1 | 0x200;
  }
  if ((param_1 & 0x40000) != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000aee5 FUN_1000aee5
 * Signature and identifiers may be inferred. Body: 1000aee5-1000af19
 * Decompiler message: 
 */

uint __cdecl FUN_1000aee5(byte param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((param_1 & 1) != 0) {
    uVar1 = 0x10;
  }
  if ((param_1 & 4) != 0) {
    uVar1 = uVar1 | 8;
  }
  if ((param_1 & 8) != 0) {
    uVar1 = uVar1 | 4;
  }
  if ((param_1 & 0x10) != 0) {
    uVar1 = uVar1 | 2;
  }
  if ((param_1 & 0x20) != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((param_1 & 2) != 0) {
    uVar1 = uVar1 | 0x80000;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000af1a FUN_1000af1a
 * Signature and identifiers may be inferred. Body: 1000af1a-1000af8e
 * Decompiler message: 
 */

uint __thiscall FUN_1000af1a(void *this,int param_1,uint param_2)

{
  BOOL BVar1;
  int iVar2;
  undefined4 local_8;
  
  if (param_1 + 1U < 0x101) {
    param_1._2_2_ = *(ushort *)(PTR_DAT_10020aa4 + param_1 * 2);
  }
  else {
    if ((PTR_DAT_10020aa4[(param_1 >> 8 & 0xffU) * 2 + 1] & 0x80) == 0) {
      local_8 = CONCAT31((int3)((uint)this >> 8),(char)param_1) & 0xffff00ff;
      iVar2 = 1;
    }
    else {
      local_8._0_2_ = CONCAT11((char)param_1,(char)((uint)param_1 >> 8));
      local_8 = CONCAT22((short)((uint)this >> 0x10),(undefined2)local_8) & 0xff00ffff;
      iVar2 = 2;
    }
    BVar1 = FUN_1000d573(1,(LPCSTR)&local_8,iVar2,(LPWORD)((int)&param_1 + 2),0,0,1);
    if (BVar1 == 0) {
      return 0;
    }
  }
  return param_1._2_2_ & param_2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000af8f gap_routine_1000af8f
 * Signature and identifiers may be inferred. Body: 1000af8f-1000af96
 * Decompiler message: 
 */

int gap_routine_1000af8f(int param_1)

{
  return param_1 + 0x20;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000af97 FUN_1000af97
 * Signature and identifiers may be inferred. Body: 1000af97-1000b005
 * Decompiler message: 
 */

uint __cdecl FUN_1000af97(uint param_1)

{
  void *extraout_ECX;
  bool bVar1;
  void *this;
  
  if (DAT_100ded60 == 0) {
    if ((0x40 < (int)param_1) && ((int)param_1 < 0x5b)) {
      return param_1 + 0x20;
    }
  }
  else {
    InterlockedIncrement(&DAT_100deef0);
    bVar1 = DAT_100deee0 != 0;
    this = extraout_ECX;
    if (bVar1) {
      InterlockedDecrement(&DAT_100deef0);
      this = (void *)0x13;
      FUN_10009fed(0x13);
    }
    param_1 = FUN_1000b006(this,param_1);
    if (bVar1) {
      FUN_1000a04e(0x13);
    }
    else {
      InterlockedDecrement(&DAT_100deef0);
    }
  }
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b006 FUN_1000b006
 * Signature and identifiers may be inferred. Body: 1000b006-1000b0d0
 * Decompiler message: 
 */

uint __thiscall FUN_1000b006(void *this,uint param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  void *local_8;
  
  uVar1 = param_1;
  if (DAT_100ded60 == 0) {
    if ((0x40 < (int)param_1) && ((int)param_1 < 0x5b)) {
      uVar1 = param_1 + 0x20;
    }
  }
  else {
    iVar3 = 1;
    local_8 = this;
    if ((int)param_1 < 0x100) {
      if (DAT_10020a98 < 2) {
        uVar2 = (byte)PTR_DAT_10020aa4[param_1 * 2] & 1;
      }
      else {
        uVar2 = FUN_1000af1a(this,param_1,1);
      }
      if (uVar2 == 0) {
        return uVar1;
      }
    }
    if ((PTR_DAT_10020aa4[((int)uVar1 >> 8 & 0xffU) * 2 + 1] & 0x80) == 0) {
      param_1 = CONCAT31((int3)(param_1 >> 8),(char)uVar1) & 0xffff00ff;
    }
    else {
      uVar2 = param_1 >> 0x10;
      param_1._0_2_ = CONCAT11((char)uVar1,(char)(uVar1 >> 8));
      param_1 = CONCAT22((short)uVar2,(undefined2)param_1) & 0xff00ffff;
      iVar3 = 2;
    }
    iVar3 = FUN_1000dd35(DAT_100ded60,0x100,(char *)&param_1,iVar3,(LPWSTR)&local_8,3,0,1);
    if (iVar3 != 0) {
      if (iVar3 == 1) {
        uVar1 = (uint)local_8 & 0xff;
      }
      else {
        uVar1 = (uint)local_8 & 0xffff;
      }
    }
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b0d1 FUN_1000b0d1
 * Signature and identifiers may be inferred. Body: 1000b0d1-1000b119
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b0d1(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  if ((*(uint *)(param_1 + (param_2 / 0x20) * 4) & ~(-1 << (0x1fU - (char)(param_2 % 0x20) & 0x1f)))
      != 0) {
    return 0;
  }
  iVar2 = param_2 / 0x20 + 1;
  if (iVar2 < 3) {
    piVar1 = (int *)(param_1 + iVar2 * 4);
    do {
      if (*piVar1 != 0) {
        return 0;
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 < 3);
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b11a FUN_1000b11a
 * Signature and identifiers may be inferred. Body: 1000b11a-1000b16f
 * Decompiler message: 
 */

void __cdecl FUN_1000b11a(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  
  puVar3 = (uint *)(param_1 + (param_2 / 0x20) * 4);
  iVar1 = FUN_1000df84(*puVar3,1 << (0x1fU - (char)(param_2 % 0x20) & 0x1f),puVar3);
  iVar2 = param_2 / 0x20 + -1;
  if (-1 < iVar2) {
    puVar3 = (uint *)(param_1 + iVar2 * 4);
    do {
      if (iVar1 == 0) {
        return;
      }
      iVar1 = FUN_1000df84(*puVar3,1,puVar3);
      iVar2 = iVar2 + -1;
      puVar3 = puVar3 + -1;
    } while (-1 < iVar2);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b170 FUN_1000b170
 * Signature and identifiers may be inferred. Body: 1000b170-1000b1fb
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b170(int param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 local_8;
  
  local_8 = 0;
  puVar1 = (uint *)(param_1 + (param_2 / 0x20) * 4);
  bVar3 = 0x1f - (char)(param_2 % 0x20);
  if (((*puVar1 & 1 << (bVar3 & 0x1f)) != 0) &&
     (iVar2 = FUN_1000b0d1(param_1,param_2 + 1), iVar2 == 0)) {
    local_8 = FUN_1000b11a(param_1,param_2 + -1);
  }
  *puVar1 = *puVar1 & -1 << (bVar3 & 0x1f);
  iVar2 = param_2 / 0x20 + 1;
  if (iVar2 < 3) {
    puVar5 = (undefined4 *)(param_1 + iVar2 * 4);
    for (iVar4 = 3 - iVar2; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
  }
  return local_8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b1fc FUN_1000b1fc
 * Signature and identifiers may be inferred. Body: 1000b1fc-1000b216
 * Decompiler message: 
 */

void __cdecl FUN_1000b1fc(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1 - (int)param_2;
  iVar2 = 3;
  do {
    *(undefined4 *)(iVar1 + (int)param_2) = *param_2;
    param_2 = param_2 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b217 FUN_1000b217
 * Signature and identifiers may be inferred. Body: 1000b217-1000b222
 * Decompiler message: 
 */

void __cdecl FUN_1000b217(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b223 FUN_1000b223
 * Signature and identifiers may be inferred. Body: 1000b223-1000b23d
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b223(int *param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*param_1 != 0) {
      return 0;
    }
    iVar1 = iVar1 + 1;
    param_1 = param_1 + 1;
  } while (iVar1 < 3);
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b23e FUN_1000b23e
 * Signature and identifiers may be inferred. Body: 1000b23e-1000b2ca
 * Decompiler message: 
 */

void __cdecl FUN_1000b23e(uint *param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  int local_8;
  
  local_8 = 3;
  iVar2 = (int)param_2 / 0x20;
  iVar5 = (int)param_2 % 0x20;
  param_2 = 0;
  bVar3 = (byte)iVar5;
  puVar6 = param_1;
  do {
    uVar1 = *puVar6;
    *puVar6 = uVar1 >> (bVar3 & 0x1f) | param_2;
    puVar6 = puVar6 + 1;
    param_2 = (uVar1 & ~(-1 << (bVar3 & 0x1f))) << (0x20 - bVar3 & 0x1f);
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  iVar5 = 2;
  iVar4 = 8;
  do {
    if (iVar5 < iVar2) {
      *(undefined4 *)(iVar4 + (int)param_1) = 0;
    }
    else {
      *(undefined4 *)(iVar4 + (int)param_1) = *(undefined4 *)(iVar4 + iVar2 * -4 + (int)param_1);
    }
    iVar5 = iVar5 + -1;
    iVar4 = iVar4 + -4;
  } while (-1 < iVar4);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b2cb FUN_1000b2cb
 * Signature and identifiers may be inferred. Body: 1000b2cb-1000b436
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b2cb(ushort *param_1,uint *param_2,int *param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 local_1c [3];
  uint local_10;
  uint local_c;
  int local_8;
  
  uVar1 = param_1[5];
  local_10 = *(uint *)(param_1 + 3);
  local_c = *(uint *)(param_1 + 1);
  uVar3 = uVar1 & 0x7fff;
  iVar4 = uVar3 - 0x3fff;
  local_8 = (uint)*param_1 << 0x10;
  if (iVar4 == -0x3fff) {
    iVar4 = 0;
    iVar2 = FUN_1000b223((int *)&local_10);
    if (iVar2 != 0) {
LAB_1000b3f7:
      uVar5 = 0;
      goto LAB_1000b3f9;
    }
    FUN_1000b217(&local_10);
  }
  else {
    FUN_1000b1fc((int)local_1c,&local_10);
    iVar2 = FUN_1000b170((int)&local_10,param_3[2]);
    if (iVar2 != 0) {
      iVar4 = uVar3 - 0x3ffe;
    }
    iVar2 = param_3[1];
    if (iVar4 < iVar2 - param_3[2]) {
      FUN_1000b217(&local_10);
    }
    else {
      if (iVar2 < iVar4) {
        if (*param_3 <= iVar4) {
          FUN_1000b217(&local_10);
          local_10 = local_10 | 0x80000000;
          FUN_1000b23e(&local_10,param_3[3]);
          iVar4 = param_3[5] + *param_3;
          uVar5 = 1;
          goto LAB_1000b3f9;
        }
        local_10 = local_10 & 0x7fffffff;
        iVar4 = param_3[5] + iVar4;
        FUN_1000b23e(&local_10,param_3[3]);
        goto LAB_1000b3f7;
      }
      FUN_1000b1fc((int)&local_10,local_1c);
      FUN_1000b23e(&local_10,iVar2 - iVar4);
      FUN_1000b170((int)&local_10,param_3[2]);
      FUN_1000b23e(&local_10,param_3[3] + 1);
    }
  }
  iVar4 = 0;
  uVar5 = 2;
LAB_1000b3f9:
  local_10 = iVar4 << (0x1fU - (char)param_3[3] & 0x1f) |
             -(uint)((uVar1 & 0x8000) != 0) & 0x80000000 | local_10;
  if (param_3[4] == 0x40) {
    param_2[1] = local_10;
    *param_2 = local_c;
  }
  else if (param_3[4] == 0x20) {
    *param_2 = local_10;
  }
  return uVar5;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b437 FUN_1000b437
 * Signature and identifiers may be inferred. Body: 1000b437-1000b44c
 * Decompiler message: 
 */

void __cdecl FUN_1000b437(ushort *param_1,uint *param_2)

{
  FUN_1000b2cb(param_1,param_2,(int *)&DAT_10020cb0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b44d FUN_1000b44d
 * Signature and identifiers may be inferred. Body: 1000b44d-1000b462
 * Decompiler message: 
 */

void __cdecl FUN_1000b44d(ushort *param_1,uint *param_2)

{
  FUN_1000b2cb(param_1,param_2,(int *)&DAT_10020cc8);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b463 FUN_1000b463
 * Signature and identifiers may be inferred. Body: 1000b463-1000b4dc
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b463(ushort *param_1,undefined4 *param_2)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_8 = 0;
  uVar1 = param_1[5];
  local_14 = *(undefined4 *)(param_1 + 3);
  local_10 = *(undefined4 *)(param_1 + 1);
  local_c = (uint)*param_1 << 0x10;
  uVar3 = uVar1 & 0x7fff;
  iVar2 = FUN_1000b170((int)&local_14,0x40);
  if (iVar2 != 0) {
    local_14 = 0x80000000;
    uVar3 = uVar3 + 1;
  }
  if (uVar3 == 0x7fff) {
    local_8 = 1;
  }
  param_2[1] = local_14;
  *(ushort *)(param_2 + 2) = uVar1 & 0x8000 | uVar3;
  *param_2 = local_10;
  return local_8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b4dd FUN_1000b4dd
 * Signature and identifiers may be inferred. Body: 1000b4dd-1000b509
 * Decompiler message: 
 */

void __thiscall FUN_1000b4dd(void *this,uint *param_1,byte *param_2)

{
  ushort local_10 [6];
  
  FUN_1000e125(this,local_10,(int *)&param_2,param_2,0,0,0,0);
  FUN_1000b437(local_10,param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b50a FUN_1000b50a
 * Signature and identifiers may be inferred. Body: 1000b50a-1000b537
 * Decompiler message: 
 */

void __thiscall FUN_1000b50a(void *this,undefined4 *param_1,byte *param_2)

{
  ushort local_10 [6];
  
  FUN_1000e125(this,local_10,(int *)&param_2,param_2,1,0,0,0);
  FUN_1000b463(local_10,param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b538 FUN_1000b538
 * Signature and identifiers may be inferred. Body: 1000b538-1000b564
 * Decompiler message: 
 */

void __thiscall FUN_1000b538(void *this,uint *param_1,byte *param_2)

{
  ushort local_10 [6];
  
  FUN_1000e125(this,local_10,(int *)&param_2,param_2,0,0,0,0);
  FUN_1000b44d(local_10,param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b565 FUN_1000b565
 * Signature and identifiers may be inferred. Body: 1000b565-1000b5db
 * Decompiler message: 
 */

void __cdecl FUN_1000b565(char *param_1,int param_2,int param_3)

{
  char *_Str;
  char *pcVar1;
  char *pcVar2;
  size_t sVar3;
  char *pcVar4;
  char cVar5;
  
  pcVar1 = param_1;
  pcVar4 = *(char **)(param_3 + 0xc);
  _Str = param_1 + 1;
  *param_1 = '0';
  pcVar2 = _Str;
  if (0 < param_2) {
    param_1 = (char *)param_2;
    param_2 = 0;
    do {
      cVar5 = *pcVar4;
      if (cVar5 == '\0') {
        cVar5 = '0';
      }
      else {
        pcVar4 = pcVar4 + 1;
      }
      *pcVar2 = cVar5;
      pcVar2 = pcVar2 + 1;
      param_1 = param_1 + -1;
    } while (param_1 != (char *)0x0);
  }
  *pcVar2 = '\0';
  if ((-1 < param_2) && ('4' < *pcVar4)) {
    while (pcVar2 = pcVar2 + -1, *pcVar2 == '9') {
      *pcVar2 = '0';
    }
    *pcVar2 = *pcVar2 + '\x01';
  }
  if (*pcVar1 == '1') {
    *(int *)(param_3 + 4) = *(int *)(param_3 + 4) + 1;
  }
  else {
    sVar3 = _strlen(_Str);
    FUN_1000b840((undefined4 *)pcVar1,(undefined4 *)_Str,sVar3 + 1);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b5dc FUN_1000b5dc
 * Signature and identifiers may be inferred. Body: 1000b5dc-1000b637
 * Decompiler message: 
 */

int * __cdecl FUN_1000b5dc(undefined4 param_1,undefined4 param_2,int *param_3,uint *param_4)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  undefined4 in_stack_ffffffbc;
  undefined2 uVar4;
  short local_2c;
  char local_2a;
  uint local_28 [6];
  uint local_10;
  uint uStack_c;
  undefined2 uStack_8;
  
  uVar4 = (undefined2)((uint)in_stack_ffffffbc >> 0x10);
  FUN_1000b638(&local_10,&param_1);
  iVar3 = FUN_1000e632(local_10,uStack_c,CONCAT22(uVar4,uStack_8),0x11,0,&local_2c);
  puVar2 = param_4;
  piVar1 = param_3;
  param_3[2] = iVar3;
  *param_3 = (int)local_2a;
  param_3[1] = (int)local_2c;
  FUN_1000b6f0(param_4,local_28);
  piVar1[3] = (int)puVar2;
  return piVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b638 FUN_1000b638
 * Signature and identifiers may be inferred. Body: 1000b638-1000b6ed
 * Decompiler message: 
 */

void __cdecl FUN_1000b638(uint *param_1,uint *param_2)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint local_8;
  
  uVar1 = *(ushort *)((int)param_2 + 6);
  uVar3 = (uVar1 & 0x7ff0) >> 4;
  uVar2 = *param_2;
  local_8 = 0x80000000;
  if (uVar3 == 0) {
    if (((param_2[1] & 0xfffff) == 0) && (uVar2 == 0)) {
      param_1[1] = 0;
      *param_1 = 0;
      *(undefined2 *)(param_1 + 2) = 0;
      return;
    }
    iVar4 = 0x3c01;
    local_8 = 0;
  }
  else if (uVar3 == 0x7ff) {
    iVar4 = 0x7fff;
  }
  else {
    iVar4 = uVar3 + 0x3c00;
  }
  local_8 = uVar2 >> 0x15 | (param_2[1] & 0xfffff) << 0xb | local_8;
  param_1[1] = local_8;
  *param_1 = uVar2 << 0xb;
  while ((local_8 & 0x80000000) == 0) {
    local_8 = *param_1 >> 0x1f | local_8 * 2;
    *param_1 = *param_1 * 2;
    param_1[1] = local_8;
    iVar4 = iVar4 + 0xffff;
  }
  *(ushort *)(param_1 + 2) = uVar1 & 0x8000 | (ushort)iVar4;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b6f0 FUN_1000b6f0
 * Signature and identifiers may be inferred. Body: 1000b6f0-1000b6f6
 * Decompiler message: 
 */

uint * __cdecl FUN_1000b6f0(uint *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  puVar4 = param_1;
  while (((uint)param_2 & 3) != 0) {
    bVar1 = (byte)*param_2;
    uVar3 = (uint)bVar1;
    param_2 = (uint *)((int)param_2 + 1);
    if (bVar1 == 0) goto LAB_1000b7d8;
    *(byte *)puVar4 = bVar1;
    puVar4 = (uint *)((int)puVar4 + 1);
  }
  do {
    uVar2 = *param_2;
    uVar3 = *param_2;
    param_2 = param_2 + 1;
    if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
      if ((char)uVar3 == '\0') {
LAB_1000b7d8:
        *(byte *)puVar4 = (byte)uVar3;
        return param_1;
      }
      if ((char)(uVar3 >> 8) == '\0') {
        *(short *)puVar4 = (short)uVar3;
        return param_1;
      }
      if ((uVar3 & 0xff0000) == 0) {
        *(short *)puVar4 = (short)uVar3;
        *(byte *)((int)puVar4 + 2) = 0;
        return param_1;
      }
      if ((uVar3 & 0xff000000) == 0) {
        *puVar4 = uVar3;
        return param_1;
      }
    }
    *puVar4 = uVar3;
    puVar4 = puVar4 + 1;
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b700 FUN_1000b700
 * Signature and identifiers may be inferred. Body: 1000b700-1000b7df
 * Decompiler message: 
 */

uint * __cdecl FUN_1000b700(uint *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar3 = param_1;
  do {
    if (((uint)puVar3 & 3) == 0) goto LAB_1000b71c;
    uVar4 = *puVar3;
    puVar3 = (uint *)((int)puVar3 + 1);
  } while ((byte)uVar4 != 0);
  goto LAB_1000b74f;
  while( true ) {
    if ((uVar4 & 0xff0000) == 0) {
      puVar5 = (uint *)((int)puVar5 + 2);
      goto joined_r0x1000b76b;
    }
    if ((uVar4 & 0xff000000) == 0) break;
LAB_1000b71c:
    do {
      puVar5 = puVar3;
      puVar3 = puVar5 + 1;
    } while (((*puVar5 ^ 0xffffffff ^ *puVar5 + 0x7efefeff) & 0x81010100) == 0);
    uVar4 = *puVar5;
    if ((char)uVar4 == '\0') goto joined_r0x1000b76b;
    if ((char)(uVar4 >> 8) == '\0') {
      puVar5 = (uint *)((int)puVar5 + 1);
      goto joined_r0x1000b76b;
    }
  }
LAB_1000b74f:
  puVar5 = (uint *)((int)puVar3 + -1);
joined_r0x1000b76b:
  do {
    if (((uint)param_2 & 3) == 0) {
      do {
        uVar2 = *param_2;
        uVar4 = *param_2;
        param_2 = param_2 + 1;
        if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
          if ((char)uVar4 == '\0') {
LAB_1000b7d8:
            *(byte *)puVar5 = (byte)uVar4;
            return param_1;
          }
          if ((char)(uVar4 >> 8) == '\0') {
            *(short *)puVar5 = (short)uVar4;
            return param_1;
          }
          if ((uVar4 & 0xff0000) == 0) {
            *(short *)puVar5 = (short)uVar4;
            *(byte *)((int)puVar5 + 2) = 0;
            return param_1;
          }
          if ((uVar4 & 0xff000000) == 0) {
            *puVar5 = uVar4;
            return param_1;
          }
        }
        *puVar5 = uVar4;
        puVar5 = puVar5 + 1;
      } while( true );
    }
    bVar1 = (byte)*param_2;
    uVar4 = (uint)bVar1;
    param_2 = (uint *)((int)param_2 + 1);
    if (bVar1 == 0) goto LAB_1000b7d8;
    *(byte *)puVar5 = bVar1;
    puVar5 = (uint *)((int)puVar5 + 1);
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b7e0 _memset
 * Signature and identifiers may be inferred. Body: 1000b7e0-1000b837
 * Decompiler message: 
 */

/* Library Function - Single Match
    _memset
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

void * __cdecl _memset(void *_Dst,int _Val,size_t _Size)

{
  uint uVar1;
  uint uVar2;
  size_t sVar3;
  uint *puVar4;
  
  if (_Size == 0) {
    return _Dst;
  }
  uVar1 = _Val & 0xff;
  puVar4 = _Dst;
  if (3 < _Size) {
    uVar2 = -(int)_Dst & 3;
    sVar3 = _Size;
    if (uVar2 != 0) {
      sVar3 = _Size - uVar2;
      do {
        *(undefined1 *)puVar4 = (undefined1)_Val;
        puVar4 = (uint *)((int)puVar4 + 1);
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    uVar1 = uVar1 * 0x1010101;
    _Size = sVar3 & 3;
    uVar2 = sVar3 >> 2;
    if (uVar2 != 0) {
      for (; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      }
      if (_Size == 0) {
        return _Dst;
      }
    }
  }
  do {
    *(char *)puVar4 = (char)uVar1;
    puVar4 = (uint *)((int)puVar4 + 1);
    _Size = _Size - 1;
  } while (_Size != 0);
  return _Dst;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b840 FUN_1000b840
 * Signature and identifiers may be inferred. Body: 1000b840-1000b89a;1000b89c-1000b8a2;1000b8b0-1000b8d8;1000b8dc-1000b8fe;1000b900-1000b918;1000b93c-1000b985;1000b998-1000b99e;1000b9a0-1000b9aa;1000b9ac-1000b9bc;1000b9c0-1000b9d6;1000b9d8-1000b9fd;1000ba00-1000ba08;1000ba0c-1000ba2a;1000ba38-1000ba54;1000ba58-1000ba7e;1000ba80-1000bab0;1000bad4-1000bb1d;1000bb30-1000bb36;1000bb38-1000bb44;1000bb48-1000bb5a;1000bb5c-1000bb74
 * Decompiler message: 
 */

undefined4 * __cdecl FUN_1000b840(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if ((param_2 < param_1) && (param_1 < (undefined4 *)(param_3 + (int)param_2))) {
    puVar3 = (undefined4 *)((param_3 - 4) + (int)param_2);
    puVar4 = (undefined4 *)((param_3 - 4) + (int)param_1);
    if (((uint)puVar4 & 3) == 0) {
      uVar1 = param_3 >> 2;
      uVar2 = param_3 & 3;
      if (7 < uVar1) {
        for (; uVar1 != 0; uVar1 = uVar1 - 1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + -1;
          puVar4 = puVar4 + -1;
        }
        switch(uVar2) {
        case 0:
          return param_1;
        case 2:
          goto switchD_1000b9f7_caseD_2;
        case 3:
          goto switchD_1000b9f7_caseD_3;
        }
        goto switchD_1000b9f7_caseD_1;
      }
    }
    else {
      switch(param_3) {
      case 0:
        goto switchD_1000b9f7_caseD_0;
      case 1:
        goto switchD_1000b9f7_caseD_1;
      case 2:
        goto switchD_1000b9f7_caseD_2;
      case 3:
        goto switchD_1000b9f7_caseD_3;
      default:
        uVar1 = param_3 - ((uint)puVar4 & 3);
        switch((uint)puVar4 & 3) {
        case 1:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          puVar3 = (undefined4 *)((int)puVar3 + -1);
          uVar1 = uVar1 >> 2;
          puVar4 = (undefined4 *)((int)puVar4 - 1);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_1000b9f7_caseD_2;
            case 3:
              goto switchD_1000b9f7_caseD_3;
            }
            goto switchD_1000b9f7_caseD_1;
          }
          break;
        case 2:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          puVar3 = (undefined4 *)((int)puVar3 + -2);
          puVar4 = (undefined4 *)((int)puVar4 - 2);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_1000b9f7_caseD_2;
            case 3:
              goto switchD_1000b9f7_caseD_3;
            }
            goto switchD_1000b9f7_caseD_1;
          }
          break;
        case 3:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
          puVar3 = (undefined4 *)((int)puVar3 + -3);
          puVar4 = (undefined4 *)((int)puVar4 - 3);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_1000b9f7_caseD_2;
            case 3:
              goto switchD_1000b9f7_caseD_3;
            }
            goto switchD_1000b9f7_caseD_1;
          }
        }
      }
    }
    switch(uVar1) {
    case 7:
      puVar4[7 - uVar1] = puVar3[7 - uVar1];
    case 6:
      puVar4[6 - uVar1] = puVar3[6 - uVar1];
    case 5:
      puVar4[5 - uVar1] = puVar3[5 - uVar1];
    case 4:
      puVar4[4 - uVar1] = puVar3[4 - uVar1];
    case 3:
      puVar4[3 - uVar1] = puVar3[3 - uVar1];
    case 2:
      puVar4[2 - uVar1] = puVar3[2 - uVar1];
    case 1:
      puVar4[1 - uVar1] = puVar3[1 - uVar1];
      puVar3 = puVar3 + -uVar1;
      puVar4 = puVar4 + -uVar1;
    }
    switch(uVar2) {
    case 1:
switchD_1000b9f7_caseD_1:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      return param_1;
    case 2:
switchD_1000b9f7_caseD_2:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      return param_1;
    case 3:
switchD_1000b9f7_caseD_3:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
      return param_1;
    }
switchD_1000b9f7_caseD_0:
    return param_1;
  }
  puVar3 = param_1;
  if (((uint)param_1 & 3) == 0) {
    uVar1 = param_3 >> 2;
    uVar2 = param_3 & 3;
    if (7 < uVar1) {
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar3 = *param_2;
        param_2 = param_2 + 1;
        puVar3 = puVar3 + 1;
      }
      switch(uVar2) {
      case 0:
        return param_1;
      case 2:
        goto switchD_1000b875_caseD_2;
      case 3:
        goto switchD_1000b875_caseD_3;
      }
      goto switchD_1000b875_caseD_1;
    }
  }
  else {
    switch(param_3) {
    case 0:
      goto switchD_1000b875_caseD_0;
    case 1:
      goto switchD_1000b875_caseD_1;
    case 2:
      goto switchD_1000b875_caseD_2;
    case 3:
      goto switchD_1000b875_caseD_3;
    default:
      uVar1 = (param_3 - 4) + ((uint)param_1 & 3);
      switch((uint)param_1 & 3) {
      case 1:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 2) = *(undefined1 *)((int)param_2 + 2);
        param_2 = (undefined4 *)((int)param_2 + 3);
        puVar3 = (undefined4 *)((int)param_1 + 3);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_1000b875_caseD_2;
          case 3:
            goto switchD_1000b875_caseD_3;
          }
          goto switchD_1000b875_caseD_1;
        }
        break;
      case 2:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        param_2 = (undefined4 *)((int)param_2 + 2);
        puVar3 = (undefined4 *)((int)param_1 + 2);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_1000b875_caseD_2;
          case 3:
            goto switchD_1000b875_caseD_3;
          }
          goto switchD_1000b875_caseD_1;
        }
        break;
      case 3:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        param_2 = (undefined4 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        puVar3 = (undefined4 *)((int)param_1 + 1);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_1000b875_caseD_2;
          case 3:
            goto switchD_1000b875_caseD_3;
          }
          goto switchD_1000b875_caseD_1;
        }
      }
    }
  }
  switch(uVar1) {
  case 7:
    puVar3[uVar1 - 7] = param_2[uVar1 - 7];
  case 6:
    puVar3[uVar1 - 6] = param_2[uVar1 - 6];
  case 5:
    puVar3[uVar1 - 5] = param_2[uVar1 - 5];
  case 4:
    puVar3[uVar1 - 4] = param_2[uVar1 - 4];
  case 3:
    puVar3[uVar1 - 3] = param_2[uVar1 - 3];
  case 2:
    puVar3[uVar1 - 2] = param_2[uVar1 - 2];
  case 1:
    puVar3[uVar1 - 1] = param_2[uVar1 - 1];
    param_2 = param_2 + uVar1;
    puVar3 = puVar3 + uVar1;
  }
  switch(uVar2) {
  case 1:
switchD_1000b875_caseD_1:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    return param_1;
  case 2:
switchD_1000b875_caseD_2:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    return param_1;
  case 3:
switchD_1000b875_caseD_3:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)param_2 + 2);
    return param_1;
  }
switchD_1000b875_caseD_0:
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bb80 _strlen
 * Signature and identifiers may be inferred. Body: 1000bb80-1000bbfa
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strlen
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

size_t __cdecl _strlen(char *_Str)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar2 = (uint *)_Str;
  do {
    if (((uint)puVar2 & 3) == 0) goto LAB_1000bba0;
    uVar1 = *puVar2;
    puVar2 = (uint *)((int)puVar2 + 1);
  } while ((char)uVar1 != '\0');
LAB_1000bbd3:
  return (size_t)((int)puVar2 + (-1 - (int)_Str));
LAB_1000bba0:
  do {
    do {
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
    } while (((*puVar3 ^ 0xffffffff ^ *puVar3 + 0x7efefeff) & 0x81010100) == 0);
    uVar1 = *puVar3;
    if ((char)uVar1 == '\0') {
      return (int)puVar3 - (int)_Str;
    }
    if ((char)(uVar1 >> 8) == '\0') {
      return (size_t)((int)puVar3 + (1 - (int)_Str));
    }
    if ((uVar1 & 0xff0000) == 0) {
      return (size_t)((int)puVar3 + (2 - (int)_Str));
    }
  } while ((uVar1 & 0xff000000) != 0);
  goto LAB_1000bbd3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bbfb __fptrap
 * Signature and identifiers may be inferred. Body: 1000bbfb-1000bc03
 * Decompiler message: 
 */

/* Library Function - Single Match
    __fptrap
   
   Library: Visual Studio 2003 Release */

void __cdecl __fptrap(void)

{
  __amsg_exit(2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bc04 FUN_1000bc04
 * Signature and identifiers may be inferred. Body: 1000bc04-1000bc68
 * Decompiler message: 
 */

DWORD __cdecl FUN_1000bc04(uint param_1,LONG param_2,DWORD param_3)

{
  DWORD DVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ec51(param_1);
    DVar1 = FUN_1000bc69(param_1,param_2,param_3);
    FUN_1000ecb0(param_1);
    return DVar1;
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bc69 FUN_1000bc69
 * Signature and identifiers may be inferred. Body: 1000bc69-1000bcdb
 * Decompiler message: 
 */

DWORD __cdecl FUN_1000bc69(uint param_1,LONG param_2,DWORD param_3)

{
  byte *pbVar1;
  HANDLE hFile;
  DWORD *pDVar2;
  DWORD DVar3;
  uint uVar4;
  
  hFile = (HANDLE)FUN_1000eb68(param_1);
  if (hFile == (HANDLE)0xffffffff) {
    pDVar2 = FUN_1000e938();
    *pDVar2 = 9;
  }
  else {
    DVar3 = SetFilePointer(hFile,param_2,(PLONG)0x0,param_3);
    if (DVar3 == 0xffffffff) {
      uVar4 = GetLastError();
    }
    else {
      uVar4 = 0;
    }
    if (uVar4 == 0) {
      pbVar1 = (byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24);
      *pbVar1 = *pbVar1 & 0xfd;
      return DVar3;
    }
    FUN_1000e8c5(uVar4);
  }
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bcdc FUN_1000bcdc
 * Signature and identifiers may be inferred. Body: 1000bcdc-1000bd40
 * Decompiler message: 
 */

int __cdecl FUN_1000bcdc(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ec51(param_1);
    iVar1 = FUN_1000bd41(param_1,param_2,param_3);
    FUN_1000ecb0(param_1);
    return iVar1;
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return -1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bd41 FUN_1000bd41
 * Signature and identifiers may be inferred. Body: 1000bd41-1000becb
 * Decompiler message: 
 */

int __cdecl FUN_1000bd41(DWORD param_1,char *param_2,uint param_3)

{
  int *piVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  BOOL BVar6;
  DWORD *pDVar7;
  char local_418 [1028];
  int local_14;
  DWORD local_10;
  DWORD local_c;
  char *local_8;
  
  local_c = 0;
  local_14 = 0;
  if (param_3 == 0) {
LAB_1000bd5a:
    iVar4 = 0;
  }
  else {
    piVar1 = &DAT_100e0500 + ((int)param_1 >> 5);
    iVar4 = (param_1 & 0x1f) * 0x24;
    if ((*(byte *)(*piVar1 + 4 + iVar4) & 0x20) != 0) {
      FUN_1000bc69(param_1,0,2);
    }
    if ((*(byte *)((undefined4 *)(*piVar1 + iVar4) + 1) & 0x80) == 0) {
      BVar6 = WriteFile(*(HANDLE *)(*piVar1 + iVar4),param_2,param_3,&local_10,(LPOVERLAPPED)0x0);
      if (BVar6 == 0) {
        param_1 = GetLastError();
      }
      else {
        local_c = local_10;
        param_1 = 0;
      }
LAB_1000be29:
      if (local_c != 0) {
        return local_c - local_14;
      }
      if (param_1 == 0) goto LAB_1000be9b;
      if (param_1 == 5) {
        pDVar7 = FUN_1000e938();
        *pDVar7 = 9;
        pDVar7 = FUN_1000e941();
        *pDVar7 = 5;
      }
      else {
        FUN_1000e8c5(param_1);
      }
    }
    else {
      local_8 = param_2;
      param_1 = 0;
      if (param_3 != 0) {
        do {
          pcVar5 = local_418;
          do {
            if (param_3 <= (uint)((int)local_8 - (int)param_2)) break;
            pcVar2 = local_8 + 1;
            cVar3 = *local_8;
            local_8 = pcVar2;
            if (cVar3 == '\n') {
              local_14 = local_14 + 1;
              *pcVar5 = '\r';
              pcVar5 = pcVar5 + 1;
            }
            *pcVar5 = cVar3;
            pcVar5 = pcVar5 + 1;
          } while ((int)pcVar5 - (int)local_418 < 0x400);
          BVar6 = WriteFile(*(HANDLE *)(*piVar1 + iVar4),local_418,(int)pcVar5 - (int)local_418,
                            &local_10,(LPOVERLAPPED)0x0);
          if (BVar6 == 0) {
            param_1 = GetLastError();
            goto LAB_1000be29;
          }
          local_c = local_c + local_10;
          if (((int)local_10 < (int)pcVar5 - (int)local_418) ||
             (param_3 <= (uint)((int)local_8 - (int)param_2))) goto LAB_1000be29;
        } while( true );
      }
LAB_1000be9b:
      if (((*(byte *)(*piVar1 + 4 + iVar4) & 0x40) != 0) && (*param_2 == '\x1a')) goto LAB_1000bd5a;
      pDVar7 = FUN_1000e938();
      *pDVar7 = 0x1c;
      pDVar7 = FUN_1000e941();
      *pDVar7 = 0;
    }
    iVar4 = -1;
  }
  return iVar4;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000becc FUN_1000becc
 * Signature and identifiers may be inferred. Body: 1000becc-1000bf0f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_1000becc(undefined4 *param_1)

{
  void *pvVar1;
  
  _DAT_100ded20 = _DAT_100ded20 + 1;
  pvVar1 = _malloc(0x1000);
  param_1[2] = pvVar1;
  if (pvVar1 == (void *)0x0) {
    param_1[3] = param_1[3] | 4;
    param_1[2] = param_1 + 5;
    param_1[6] = 2;
  }
  else {
    param_1[3] = param_1[3] | 8;
    param_1[6] = 0x1000;
  }
  param_1[1] = 0;
  *param_1 = param_1[2];
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bf10 FUN_1000bf10
 * Signature and identifiers may be inferred. Body: 1000bf10-1000bf38
 * Decompiler message: 
 */

byte __cdecl FUN_1000bf10(uint param_1)

{
  if (DAT_100e063c <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 0x40;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bf39 gap_routine_1000bf39
 * Signature and identifiers may be inferred. Body: 1000bf39-1000bfe0
 * Decompiler message: 
 */

void gap_routine_1000bf39(void)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = 0x14;
  if (DAT_100e04e0 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_100e04e0) goto LAB_1000bf58;
  DAT_100e04e0 = iVar1;
LAB_1000bf58:
  DAT_100df188 = FUN_1000c63f(DAT_100e04e0,4);
  if (DAT_100df188 == (int *)0x0) {
    DAT_100e04e0 = 0x14;
    DAT_100df188 = FUN_1000c63f(0x14,4);
    if (DAT_100df188 == (int *)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar1 = 0;
  ppuVar2 = &PTR_DAT_10020ce0;
  do {
    *(undefined ***)(iVar1 + (int)DAT_100df188) = ppuVar2;
    ppuVar2 = ppuVar2 + 8;
    iVar1 = iVar1 + 4;
  } while ((int)ppuVar2 < 0x10020f60);
  uVar3 = 0;
  puVar4 = (undefined4 *)0x10020cf0;
  do {
    iVar1 = *(int *)((&DAT_100e0500)[(int)uVar3 >> 5] + (uVar3 & 0x1f) * 0x24);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar3 = uVar3 + 1;
  } while ((int)puVar4 < 0x10020d50);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bff5 FUN_1000bff5
 * Signature and identifiers may be inferred. Body: 1000bff5-1000c023
 * Decompiler message: 
 */

void __cdecl FUN_1000bff5(uint param_1)

{
  if ((0x10020cdf < param_1) && (param_1 < 0x10020f41)) {
    FUN_10009fed(((int)(param_1 + 0xeffdf320) >> 5) + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c024 FUN_1000c024
 * Signature and identifiers may be inferred. Body: 1000c024-1000c046
 * Decompiler message: 
 */

void __cdecl FUN_1000c024(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10009fed(param_1 + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c047 FUN_1000c047
 * Signature and identifiers may be inferred. Body: 1000c047-1000c075
 * Decompiler message: 
 */

void __cdecl FUN_1000c047(uint param_1)

{
  if ((0x10020cdf < param_1) && (param_1 < 0x10020f41)) {
    FUN_1000a04e(((int)(param_1 + 0xeffdf320) >> 5) + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c076 FUN_1000c076
 * Signature and identifiers may be inferred. Body: 1000c076-1000c098
 * Decompiler message: 
 */

void __cdecl FUN_1000c076(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_1000a04e(param_1 + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c099 FUN_1000c099
 * Signature and identifiers may be inferred. Body: 1000c099-1000c0f1
 * Decompiler message: 
 */

int __cdecl FUN_1000c099(LPSTR param_1,WCHAR param_2)

{
  int iVar1;
  bool bVar2;
  
  InterlockedIncrement(&DAT_100deef0);
  bVar2 = DAT_100deee0 != 0;
  if (bVar2) {
    InterlockedDecrement(&DAT_100deef0);
    FUN_10009fed(0x13);
  }
  iVar1 = FUN_1000c0f2(param_1,param_2);
  if (bVar2) {
    FUN_1000a04e(0x13);
  }
  else {
    InterlockedDecrement(&DAT_100deef0);
  }
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c0f2 FUN_1000c0f2
 * Signature and identifiers may be inferred. Body: 1000c0f2-1000c15a
 * Decompiler message: 
 */

int __cdecl FUN_1000c0f2(LPSTR param_1,WCHAR param_2)

{
  LPSTR lpMultiByteStr;
  int iVar1;
  DWORD *pDVar2;
  
  lpMultiByteStr = param_1;
  if (param_1 == (LPSTR)0x0) {
    return 0;
  }
  if (DAT_100ded60 == 0) {
    if ((ushort)param_2 < 0x100) {
      *param_1 = (CHAR)param_2;
      return 1;
    }
  }
  else {
    param_1 = (LPSTR)0x0;
    iVar1 = WideCharToMultiByte(DAT_100ded70,0x220,&param_2,1,lpMultiByteStr,DAT_10020a98,
                                (LPCSTR)0x0,(LPBOOL)&param_1);
    if ((iVar1 != 0) && (param_1 == (LPSTR)0x0)) {
      return iVar1;
    }
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 0x2a;
  return -1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c160 __aulldiv
 * Signature and identifiers may be inferred. Body: 1000c160-1000c1c7
 * Decompiler message: 
 */

/* Library Function - Single Match
    __aulldiv
   
   Library: Visual Studio */

undefined8 __aulldiv(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar6;
  
  uVar9 = param_1;
  uVar6 = param_4;
  uVar7 = param_2;
  uVar3 = param_3;
  if (param_4 == 0) {
    uVar3 = param_2 / param_3;
    iVar4 = (int)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) /
                 (ulonglong)param_3);
  }
  else {
    do {
      uVar5 = uVar6 >> 1;
      uVar3 = (uint)(CONCAT14((uVar6 & 1) != 0,uVar3) >> 1);
      uVar8 = uVar7 >> 1;
      uVar9 = (uint)(CONCAT14((uVar7 & 1) != 0,uVar9) >> 1);
      uVar6 = uVar5;
      uVar7 = uVar8;
    } while (uVar5 != 0);
    uVar1 = CONCAT44(uVar8,uVar9) / (ulonglong)uVar3;
    iVar4 = (int)uVar1;
    lVar2 = (ulonglong)param_3 * (uVar1 & 0xffffffff);
    uVar3 = (uint)((ulonglong)lVar2 >> 0x20);
    uVar9 = uVar3 + iVar4 * param_4;
    if (((CARRY4(uVar3,iVar4 * param_4)) || (param_2 < uVar9)) ||
       ((param_2 <= uVar9 && (param_1 < (uint)lVar2)))) {
      iVar4 = iVar4 + -1;
    }
    uVar3 = 0;
  }
  return CONCAT44(uVar3,iVar4);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c1d0 __aullrem
 * Signature and identifiers may be inferred. Body: 1000c1d0-1000c244
 * Decompiler message: 
 */

/* Library Function - Single Match
    __aullrem
   
   Library: Visual Studio */

undefined8 __aullrem(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  
  uVar4 = param_1;
  uVar9 = param_4;
  uVar10 = param_2;
  uVar3 = param_3;
  if (param_4 == 0) {
    iVar6 = (int)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) %
                 (ulonglong)param_3);
    iVar7 = 0;
  }
  else {
    do {
      uVar5 = uVar9 >> 1;
      uVar3 = (uint)(CONCAT14((uVar9 & 1) != 0,uVar3) >> 1);
      uVar8 = uVar10 >> 1;
      uVar4 = (uint)(CONCAT14((uVar10 & 1) != 0,uVar4) >> 1);
      uVar9 = uVar5;
      uVar10 = uVar8;
    } while (uVar5 != 0);
    uVar1 = CONCAT44(uVar8,uVar4) / (ulonglong)uVar3;
    uVar3 = (int)uVar1 * param_4;
    lVar2 = (uVar1 & 0xffffffff) * (ulonglong)param_3;
    uVar9 = (uint)((ulonglong)lVar2 >> 0x20);
    uVar4 = (uint)lVar2;
    uVar10 = uVar9 + uVar3;
    if (((CARRY4(uVar9,uVar3)) || (param_2 < uVar10)) || ((param_2 <= uVar10 && (param_1 < uVar4))))
    {
      bVar11 = uVar4 < param_3;
      uVar4 = uVar4 - param_3;
      uVar10 = (uVar10 - param_4) - (uint)bVar11;
    }
    iVar6 = -(uVar4 - param_1);
    iVar7 = -(uint)(uVar4 - param_1 != 0) - ((uVar10 - param_2) - (uint)(uVar4 < param_1));
  }
  return CONCAT44(iVar7,iVar6);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c245 FUN_1000c245
 * Signature and identifiers may be inferred. Body: 1000c245-1000c25b
 * Decompiler message: 
 */

void __thiscall FUN_1000c245(void *this,byte *param_1,int *param_2,undefined1 *param_3)

{
  FUN_1000c25c(this,param_1,param_2,param_3,0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c25c FUN_1000c25c
 * Signature and identifiers may be inferred. Body: 1000c25c-1000c460
 * Decompiler message: 
 */

undefined1 * __thiscall
FUN_1000c25c(void *this,byte *param_1,int *param_2,undefined1 *param_3,uint param_4)

{
  byte *pbVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined1 *puVar4;
  uint uVar5;
  DWORD *pDVar6;
  byte bVar7;
  undefined1 *puVar8;
  undefined1 *local_c;
  byte *local_8;
  
  local_c = (undefined1 *)0x0;
  bVar7 = *param_1;
  pbVar1 = param_1;
  while( true ) {
    local_8 = pbVar1 + 1;
    if (DAT_10020a98 < 2) {
      uVar3 = (byte)PTR_DAT_10020aa4[(uint)bVar7 * 2] & 8;
      this = PTR_DAT_10020aa4;
    }
    else {
      puVar8 = &DAT_00000008;
      uVar3 = FUN_1000af1a(this,(uint)bVar7,8);
      this = puVar8;
    }
    if (uVar3 == 0) break;
    bVar7 = *local_8;
    pbVar1 = local_8;
  }
  if (bVar7 == 0x2d) {
    param_4 = param_4 | 2;
LAB_1000c2b7:
    bVar7 = *local_8;
    local_8 = pbVar1 + 2;
  }
  else if (bVar7 == 0x2b) goto LAB_1000c2b7;
  if ((((int)param_3 < 0) || (param_3 == (undefined1 *)0x1)) || (0x24 < (int)param_3)) {
    if (param_2 != (int *)0x0) {
      *param_2 = (int)param_1;
    }
    return (undefined1 *)0x0;
  }
  puVar8 = (undefined1 *)0x10;
  if (param_3 == (undefined1 *)0x0) {
    if (bVar7 != 0x30) {
      param_3 = &DAT_0000000a;
      goto LAB_1000c321;
    }
    if ((*local_8 != 0x78) && (*local_8 != 0x58)) {
      param_3 = &DAT_00000008;
      goto LAB_1000c321;
    }
    param_3 = (undefined1 *)0x10;
  }
  if (((param_3 == (undefined1 *)0x10) && (bVar7 == 0x30)) &&
     ((*local_8 == 0x78 || (*local_8 == 0x58)))) {
    bVar7 = local_8[1];
    local_8 = local_8 + 2;
  }
LAB_1000c321:
  puVar4 = (undefined1 *)(0xffffffff / ZEXT48(param_3));
  do {
    uVar3 = (uint)bVar7;
    if (DAT_10020a98 < 2) {
      uVar5 = (byte)PTR_DAT_10020aa4[uVar3 * 2] & 4;
    }
    else {
      puVar2 = (undefined1 *)0x4;
      uVar5 = FUN_1000af1a(puVar8,uVar3,4);
      puVar8 = puVar2;
    }
    if (uVar5 == 0) {
      if (DAT_10020a98 < 2) {
        uVar3 = *(ushort *)(PTR_DAT_10020aa4 + uVar3 * 2) & 0x103;
      }
      else {
        uVar3 = FUN_1000af1a(puVar8,uVar3,0x103);
      }
      if (uVar3 == 0) {
LAB_1000c3cd:
        local_8 = local_8 + -1;
        if ((param_4 & 8) == 0) {
          if (param_2 != (int *)0x0) {
            local_8 = param_1;
          }
          local_c = (undefined1 *)0x0;
        }
        else if (((param_4 & 4) != 0) ||
                (((param_4 & 1) == 0 &&
                 ((((param_4 & 2) != 0 && ((undefined1 *)0x80000000 < local_c)) ||
                  (((param_4 & 2) == 0 && ((undefined1 *)0x7fffffff < local_c)))))))) {
          pDVar6 = FUN_1000e938();
          *pDVar6 = 0x22;
          if ((param_4 & 1) == 0) {
            local_c = (undefined1 *)(((param_4 & 2) != 0) + 0x7fffffff);
          }
          else {
            local_c = (undefined1 *)0xffffffff;
          }
        }
        if (param_2 != (int *)0x0) {
          *param_2 = (int)local_8;
        }
        if ((param_4 & 2) == 0) {
          return local_c;
        }
        return (undefined1 *)-(int)local_c;
      }
      uVar3 = FUN_1000eec1((int)(char)bVar7);
      puVar8 = (undefined1 *)(uVar3 - 0x37);
    }
    else {
      puVar8 = (undefined1 *)((char)bVar7 + -0x30);
    }
    if (param_3 <= puVar8) goto LAB_1000c3cd;
    if ((local_c < puVar4) ||
       ((local_c == puVar4 && (puVar8 <= (undefined1 *)(0xffffffff % ZEXT48(param_3)))))) {
      local_c = puVar8 + (int)local_c * (int)param_3;
      param_4 = param_4 | 8;
    }
    else {
      param_4 = param_4 | 0xc;
    }
    bVar7 = *local_8;
    local_8 = local_8 + 1;
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c461 gap_routine_1000c461
 * Signature and identifiers may be inferred. Body: 1000c461-1000c477
 * Decompiler message: 
 */

void __thiscall gap_routine_1000c461(void *param_1,byte *param_2,int *param_3,undefined1 *param_4)

{
  FUN_1000c25c(param_1,param_2,param_3,param_4,1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c490 _strchr
 * Signature and identifiers may be inferred. Body: 1000c480-1000c484;1000c490-1000c54b
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strchr
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

char * __cdecl _strchr(char *_Str,int _Val)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  while (((uint)_Str & 3) != 0) {
    uVar1 = *(uint *)_Str;
    if ((char)uVar1 == (char)_Val) {
      return (char *)(uint *)_Str;
    }
    _Str = (char *)((int)_Str + 1);
    if ((char)uVar1 == '\0') {
      return (char *)0x0;
    }
  }
  while( true ) {
    while( true ) {
      uVar1 = *(uint *)_Str;
      uVar4 = uVar1 ^ CONCAT22(CONCAT11((char)_Val,(char)_Val),CONCAT11((char)_Val,(char)_Val));
      uVar3 = uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff;
      puVar5 = (uint *)((int)_Str + 4);
      if (((uVar4 ^ 0xffffffff ^ uVar4 + 0x7efefeff) & 0x81010100) != 0) break;
      _Str = (char *)puVar5;
      if ((uVar3 & 0x81010100) != 0) {
        if ((uVar3 & 0x1010100) != 0) {
          return (char *)0x0;
        }
        if ((uVar1 + 0x7efefeff & 0x80000000) == 0) {
          return (char *)0x0;
        }
      }
    }
    uVar1 = *(uint *)_Str;
    if ((char)uVar1 == (char)_Val) {
      return (char *)(uint *)_Str;
    }
    if ((char)uVar1 == '\0') {
      return (char *)0x0;
    }
    cVar2 = (char)(uVar1 >> 8);
    if (cVar2 == (char)_Val) {
      return (char *)((int)_Str + 1);
    }
    if (cVar2 == '\0') {
      return (char *)0x0;
    }
    cVar2 = (char)(uVar1 >> 0x10);
    if (cVar2 == (char)_Val) {
      return (char *)((int)_Str + 2);
    }
    if (cVar2 == '\0') break;
    cVar2 = (char)(uVar1 >> 0x18);
    if (cVar2 == (char)_Val) {
      return (char *)((int)_Str + 3);
    }
    _Str = (char *)puVar5;
    if (cVar2 == '\0') {
      return (char *)0x0;
    }
  }
  return (char *)0x0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c550 _strstr
 * Signature and identifiers may be inferred. Body: 1000c550-1000c5cf
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strstr
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

char * __cdecl _strstr(char *_Str,char *_SubStr)

{
  char *pcVar1;
  char *pcVar2;
  char cVar3;
  uint uVar4;
  char cVar5;
  uint uVar6;
  uint uVar7;
  char *pcVar8;
  uint *puVar9;
  char *pcVar10;
  
  cVar3 = *_SubStr;
  if (cVar3 == '\0') {
    return _Str;
  }
  if (_SubStr[1] == '\0') {
    while (((uint)_Str & 3) != 0) {
      uVar4 = *(uint *)_Str;
      if ((char)uVar4 == cVar3) {
        return (char *)(uint *)_Str;
      }
      _Str = (char *)((int)_Str + 1);
      if ((char)uVar4 == '\0') {
        return (char *)0x0;
      }
    }
    while( true ) {
      while( true ) {
        uVar4 = *(uint *)_Str;
        uVar7 = uVar4 ^ CONCAT22(CONCAT11(cVar3,cVar3),CONCAT11(cVar3,cVar3));
        uVar6 = uVar4 ^ 0xffffffff ^ uVar4 + 0x7efefeff;
        puVar9 = (uint *)((int)_Str + 4);
        if (((uVar7 ^ 0xffffffff ^ uVar7 + 0x7efefeff) & 0x81010100) != 0) break;
        _Str = (char *)puVar9;
        if ((uVar6 & 0x81010100) != 0) {
          if ((uVar6 & 0x1010100) != 0) {
            return (char *)0x0;
          }
          if ((uVar4 + 0x7efefeff & 0x80000000) == 0) {
            return (char *)0x0;
          }
        }
      }
      uVar4 = *(uint *)_Str;
      if ((char)uVar4 == cVar3) {
        return (char *)(uint *)_Str;
      }
      if ((char)uVar4 == '\0') {
        return (char *)0x0;
      }
      cVar5 = (char)(uVar4 >> 8);
      if (cVar5 == cVar3) {
        return (char *)((int)_Str + 1);
      }
      if (cVar5 == '\0') {
        return (char *)0x0;
      }
      cVar5 = (char)(uVar4 >> 0x10);
      if (cVar5 == cVar3) {
        return (char *)((int)_Str + 2);
      }
      if (cVar5 == '\0') break;
      cVar5 = (char)(uVar4 >> 0x18);
      if (cVar5 == cVar3) {
        return (char *)((int)_Str + 3);
      }
      _Str = (char *)puVar9;
      if (cVar5 == '\0') {
        return (char *)0x0;
      }
    }
    return (char *)0x0;
  }
  do {
    cVar5 = *_Str;
    do {
      while (_Str = _Str + 1, cVar5 != cVar3) {
        if (cVar5 == '\0') {
          return (char *)0x0;
        }
        cVar5 = *_Str;
      }
      cVar5 = *_Str;
      pcVar10 = _Str + 1;
      pcVar8 = _SubStr;
    } while (cVar5 != _SubStr[1]);
    do {
      if (pcVar8[2] == '\0') {
LAB_1000c5c3:
        return _Str + -1;
      }
      if (*pcVar10 != pcVar8[2]) break;
      pcVar1 = pcVar8 + 3;
      if (*pcVar1 == '\0') goto LAB_1000c5c3;
      pcVar2 = pcVar10 + 1;
      pcVar8 = pcVar8 + 2;
      pcVar10 = pcVar10 + 2;
    } while (*pcVar1 == *pcVar2);
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c5d0 _strncmp
 * Signature and identifiers may be inferred. Body: 1000c5d0-1000c607
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strncmp
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

int __cdecl _strncmp(char *_Str1,char *_Str2,size_t _MaxCount)

{
  char cVar1;
  char cVar2;
  size_t sVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  
  uVar5 = 0;
  sVar3 = _MaxCount;
  pcVar6 = _Str1;
  if (_MaxCount != 0) {
    do {
      if (sVar3 == 0) break;
      sVar3 = sVar3 - 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    iVar4 = _MaxCount - sVar3;
    do {
      pcVar6 = _Str2;
      pcVar7 = _Str1;
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pcVar7 = _Str1 + 1;
      pcVar6 = _Str2 + 1;
      cVar2 = *_Str1;
      cVar1 = *_Str2;
      _Str2 = pcVar6;
      _Str1 = pcVar7;
    } while (cVar1 == cVar2);
    uVar5 = 0;
    if ((byte)pcVar6[-1] <= (byte)pcVar7[-1]) {
      if (pcVar6[-1] == pcVar7[-1]) {
        return 0;
      }
      uVar5 = 0xfffffffe;
    }
    uVar5 = ~uVar5;
  }
  return uVar5;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c610 FUN_1000c610
 * Signature and identifiers may be inferred. Body: 1000c610-1000c63e
 * Decompiler message: 
 */

/* WARNING: Unable to track spacebase fully for stack */

void FUN_1000c610(void)

{
  uint in_EAX;
  undefined1 *puVar1;
  undefined4 unaff_retaddr;
  
  puVar1 = &stack0x00000004;
  for (; 0xfff < in_EAX; in_EAX = in_EAX - 0x1000) {
    puVar1 = puVar1 + -0x1000;
  }
  *(undefined4 *)(puVar1 + (-4 - in_EAX)) = unaff_retaddr;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c63f FUN_1000c63f
 * Signature and identifiers may be inferred. Body: 1000c63f-1000c6d2;1000c6e1-1000c75b;1000c76a-1000c77b
 * Decompiler message: 
 */

int * __cdecl FUN_1000c63f(int param_1,int param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint *_Size;
  int *local_24;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019d10;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  puVar2 = (uint *)(param_1 * param_2);
  puVar3 = puVar2;
  ExceptionList = &local_14;
  if (puVar2 < (uint *)0xffffffe1) {
    if (puVar2 == (uint *)0x0) {
      puVar3 = (uint *)0x1;
    }
    puVar3 = (uint *)((int)puVar3 + 0xfU & 0xfffffff0);
    ExceptionList = &local_14;
  }
  do {
    local_24 = (int *)0x0;
    if (puVar3 < (uint *)0xffffffe1) {
      if (DAT_100e069c == 3) {
        if (puVar2 <= DAT_100e0688) {
          FUN_10009fed(9);
          local_8 = 0;
          local_24 = FUN_10008b60(puVar2);
          local_8 = 0xffffffff;
          FUN_1000c6d8();
          _Size = puVar2;
          if (local_24 == (int *)0x0) goto LAB_1000c72c;
LAB_1000c71b:
          _memset(local_24,0,(size_t)_Size);
        }
LAB_1000c727:
        if (local_24 != (int *)0x0) {
          ExceptionList = local_14;
          return local_24;
        }
      }
      else {
        if ((DAT_100e069c != 2) || (DAT_10020904 < puVar3)) goto LAB_1000c727;
        FUN_10009fed(9);
        local_8 = 1;
        local_24 = FUN_10009a25((uint)puVar3 >> 4);
        local_8 = 0xffffffff;
        FUN_1000c761();
        _Size = puVar3;
        if (local_24 != (int *)0x0) goto LAB_1000c71b;
      }
LAB_1000c72c:
      local_24 = HeapAlloc(DAT_100e068c,8,(SIZE_T)puVar3);
    }
    if (local_24 != (int *)0x0) {
      ExceptionList = local_14;
      return local_24;
    }
    if (DAT_100deb60 == 0) {
      ExceptionList = local_14;
      return (int *)0x0;
    }
    iVar1 = FUN_1000845d(puVar3);
    if (iVar1 == 0) {
      ExceptionList = local_14;
      return (int *)0x0;
    }
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c6d8 FUN_1000c6d8
 * Signature and identifiers may be inferred. Body: 1000c6d8-1000c6e0
 * Decompiler message: 
 */

void FUN_1000c6d8(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c761 FUN_1000c761
 * Signature and identifiers may be inferred. Body: 1000c761-1000c769
 * Decompiler message: 
 */

void FUN_1000c761(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c77c FUN_1000c77c
 * Signature and identifiers may be inferred. Body: 1000c77c-1000c8b9
 * Decompiler message: 
 */

LONG __cdecl FUN_1000c77c(int param_1,_EXCEPTION_POINTERS *param_2)

{
  code *pcVar1;
  DWORD DVar2;
  DWORD DVar3;
  DWORD *pDVar4;
  int *piVar5;
  LONG LVar6;
  int iVar7;
  int iVar8;
  
  pDVar4 = FUN_1000a40f();
  piVar5 = FUN_1000c8ba(param_1,(int *)pDVar4[0x14]);
  if ((piVar5 == (int *)0x0) || (pcVar1 = (code *)piVar5[2], pcVar1 == (code *)0x0)) {
    LVar6 = UnhandledExceptionFilter(param_2);
  }
  else if (pcVar1 == (code *)0x5) {
    piVar5[2] = 0;
    LVar6 = 1;
  }
  else {
    if (pcVar1 != (code *)0x1) {
      DVar2 = pDVar4[0x15];
      pDVar4[0x15] = (DWORD)param_2;
      if (piVar5[1] == 8) {
        if (DAT_10020fd8 < DAT_10020fdc + DAT_10020fd8) {
          iVar7 = DAT_10020fd8 * 0xc;
          iVar8 = DAT_10020fd8;
          do {
            *(undefined4 *)(iVar7 + 8 + pDVar4[0x14]) = 0;
            iVar8 = iVar8 + 1;
            iVar7 = iVar7 + 0xc;
          } while (iVar8 < DAT_10020fdc + DAT_10020fd8);
        }
        iVar7 = *piVar5;
        DVar3 = pDVar4[0x16];
        if (iVar7 == -0x3fffff72) {
          pDVar4[0x16] = 0x83;
        }
        else if (iVar7 == -0x3fffff70) {
          pDVar4[0x16] = 0x81;
        }
        else if (iVar7 == -0x3fffff6f) {
          pDVar4[0x16] = 0x84;
        }
        else if (iVar7 == -0x3fffff6d) {
          pDVar4[0x16] = 0x85;
        }
        else if (iVar7 == -0x3fffff73) {
          pDVar4[0x16] = 0x82;
        }
        else if (iVar7 == -0x3fffff71) {
          pDVar4[0x16] = 0x86;
        }
        else if (iVar7 == -0x3fffff6e) {
          pDVar4[0x16] = 0x8a;
        }
        (*pcVar1)(8,pDVar4[0x16]);
        pDVar4[0x16] = DVar3;
      }
      else {
        piVar5[2] = 0;
        (*pcVar1)(piVar5[1]);
      }
      pDVar4[0x15] = DVar2;
    }
    LVar6 = -1;
  }
  return LVar6;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c8ba FUN_1000c8ba
 * Signature and identifiers may be inferred. Body: 1000c8ba-1000c8f3
 * Decompiler message: 
 */

int * __cdecl FUN_1000c8ba(int param_1,int *param_2)

{
  int *piVar1;
  
  piVar1 = param_2;
  if (*param_2 != param_1) {
    do {
      piVar1 = piVar1 + 3;
      if (param_2 + DAT_10020fe4 * 3 <= piVar1) break;
    } while (*piVar1 != param_1);
  }
  if ((param_2 + DAT_10020fe4 * 3 <= piVar1) || (*piVar1 != param_1)) {
    piVar1 = (int *)0x0;
  }
  return piVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c8f4 FUN_1000c8f4
 * Signature and identifiers may be inferred. Body: 1000c8f4-1000caa0
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000c8f4(int param_1)

{
  BYTE *pBVar1;
  byte *pbVar2;
  byte bVar3;
  byte bVar4;
  UINT CodePage;
  UINT *pUVar5;
  BOOL BVar6;
  uint uVar7;
  uint uVar8;
  BYTE *pBVar9;
  int iVar10;
  byte *pbVar11;
  int iVar12;
  byte *pbVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  _cpinfo local_1c;
  uint local_8;
  
  FUN_10009fed(0x19);
  CodePage = FUN_1000caa1(param_1);
  if (CodePage != DAT_100deef4) {
    if (CodePage != 0) {
      iVar12 = 0;
      pUVar5 = &DAT_10020ff0;
LAB_1000c931:
      if (*pUVar5 != CodePage) goto code_r0x1000c935;
      local_8 = 0;
      puVar15 = &DAT_100df080;
      for (iVar10 = 0x40; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar15 = 0;
        puVar15 = puVar15 + 1;
      }
      iVar12 = iVar12 * 0x30;
      *(undefined1 *)puVar15 = 0;
      pbVar13 = (byte *)(iVar12 + 0x10021000);
      do {
        bVar3 = *pbVar13;
        pbVar11 = pbVar13;
        while ((bVar3 != 0 && (bVar3 = pbVar11[1], bVar3 != 0))) {
          uVar8 = (uint)*pbVar11;
          if (uVar8 <= bVar3) {
            bVar4 = (&DAT_10020fe8)[local_8];
            do {
              pbVar2 = (byte *)((int)&DAT_100df080 + uVar8 + 1);
              *pbVar2 = *pbVar2 | bVar4;
              uVar8 = uVar8 + 1;
            } while (uVar8 <= bVar3);
          }
          pbVar11 = pbVar11 + 2;
          bVar3 = *pbVar11;
        }
        local_8 = local_8 + 1;
        pbVar13 = pbVar13 + 8;
      } while (local_8 < 4);
      DAT_100def7c = 1;
      DAT_100deef4 = CodePage;
      DAT_100df184 = FUN_1000caeb(CodePage);
      DAT_100def70 = *(undefined4 *)(iVar12 + 0x10020ff4);
      DAT_100def74 = *(undefined4 *)(iVar12 + 0x10020ff8);
      DAT_100def78 = *(undefined4 *)(iVar12 + 0x10020ffc);
      goto LAB_1000ca85;
    }
    goto LAB_1000ca80;
  }
  goto LAB_1000c91b;
code_r0x1000c935:
  pUVar5 = pUVar5 + 0xc;
  iVar12 = iVar12 + 1;
  if ((UINT *)0x100210df < pUVar5) goto code_r0x1000c940;
  goto LAB_1000c931;
code_r0x1000c940:
  BVar6 = GetCPInfo(CodePage,&local_1c);
  uVar8 = 1;
  if (BVar6 == 1) {
    DAT_100df184 = 0;
    puVar15 = &DAT_100df080;
    for (iVar12 = 0x40; iVar12 != 0; iVar12 = iVar12 + -1) {
      *puVar15 = 0;
      puVar15 = puVar15 + 1;
    }
    *(undefined1 *)puVar15 = 0;
    if (local_1c.MaxCharSize < 2) {
      DAT_100def7c = 0;
      DAT_100deef4 = CodePage;
    }
    else {
      DAT_100deef4 = CodePage;
      if (local_1c.LeadByte[0] != '\0') {
        pBVar9 = local_1c.LeadByte + 1;
        do {
          bVar3 = *pBVar9;
          if (bVar3 == 0) break;
          for (uVar7 = (uint)pBVar9[-1]; uVar7 <= bVar3; uVar7 = uVar7 + 1) {
            pbVar13 = (byte *)((int)&DAT_100df080 + uVar7 + 1);
            *pbVar13 = *pbVar13 | 4;
          }
          pBVar1 = pBVar9 + 1;
          pBVar9 = pBVar9 + 2;
        } while (*pBVar1 != 0);
      }
      do {
        pbVar13 = (byte *)((int)&DAT_100df080 + uVar8 + 1);
        *pbVar13 = *pbVar13 | 8;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0xff);
      DAT_100df184 = FUN_1000caeb(CodePage);
      DAT_100def7c = 1;
    }
    DAT_100def70 = 0;
    DAT_100def74 = 0;
    DAT_100def78 = 0;
  }
  else {
    if (DAT_100ded24 == 0) {
      uVar14 = 0xffffffff;
      goto LAB_1000ca92;
    }
LAB_1000ca80:
    FUN_1000cb1e();
  }
LAB_1000ca85:
  FUN_1000cb47();
LAB_1000c91b:
  uVar14 = 0;
LAB_1000ca92:
  FUN_1000a04e(0x19);
  return uVar14;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000caa1 FUN_1000caa1
 * Signature and identifiers may be inferred. Body: 1000caa1-1000caea
 * Decompiler message: 
 */

int __cdecl FUN_1000caa1(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_100ded24 = 1;
                    /* WARNING: Could not recover jumptable at 0x1000cabb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_100ded24 = 1;
                    /* WARNING: Could not recover jumptable at 0x1000cad0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_100ded70;
  }
  DAT_100ded24 = (uint)bVar2;
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000caeb FUN_1000caeb
 * Signature and identifiers may be inferred. Body: 1000caeb-1000cb1d
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000caeb(int param_1)

{
  if (param_1 == 0x3a4) {
    return 0x411;
  }
  if (param_1 == 0x3a8) {
    return 0x804;
  }
  if (param_1 == 0x3b5) {
    return 0x412;
  }
  if (param_1 != 0x3b6) {
    return 0;
  }
  return 0x404;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000cb1e FUN_1000cb1e
 * Signature and identifiers may be inferred. Body: 1000cb1e-1000cb46
 * Decompiler message: 
 */

void FUN_1000cb1e(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_100df080;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_100deef4 = 0;
  DAT_100def7c = 0;
  DAT_100df184 = 0;
  DAT_100def70 = 0;
  DAT_100def74 = 0;
  DAT_100def78 = 0;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000cb47 FUN_1000cb47
 * Signature and identifiers may be inferred. Body: 1000cb47-1000cccb
 * Decompiler message: 
 */

void FUN_1000cb47(void)

{
  byte *pbVar1;
  BOOL BVar2;
  uint uVar3;
  char cVar4;
  uint uVar5;
  uint uVar6;
  ushort *puVar7;
  undefined1 uVar8;
  BYTE *pBVar9;
  CHAR *pCVar10;
  WORD local_518 [256];
  WCHAR local_318 [128];
  WCHAR local_218 [128];
  CHAR local_118 [256];
  _cpinfo local_18;
  
  BVar2 = GetCPInfo(DAT_100deef4,&local_18);
  if (BVar2 == 1) {
    uVar3 = 0;
    do {
      local_118[uVar3] = (CHAR)uVar3;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x100);
    local_118[0] = ' ';
    if (local_18.LeadByte[0] != 0) {
      pBVar9 = local_18.LeadByte + 1;
      do {
        uVar3 = (uint)local_18.LeadByte[0];
        if (uVar3 <= *pBVar9) {
          uVar5 = (*pBVar9 - uVar3) + 1;
          uVar6 = uVar5 >> 2;
          pCVar10 = local_118 + uVar3;
          while (uVar6 != 0) {
            uVar6 = uVar6 - 1;
            builtin_memcpy(pCVar10,"    ",4);
            pCVar10 = pCVar10 + 4;
          }
          for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
            *pCVar10 = ' ';
            pCVar10 = pCVar10 + 1;
          }
        }
        local_18.LeadByte[0] = pBVar9[1];
        pBVar9 = pBVar9 + 2;
      } while (local_18.LeadByte[0] != 0);
    }
    FUN_1000d573(1,local_118,0x100,local_518,DAT_100deef4,DAT_100df184,0);
    FUN_1000dd35(DAT_100df184,0x100,local_118,0x100,local_218,0x100,DAT_100deef4,0);
    FUN_1000dd35(DAT_100df184,0x200,local_118,0x100,local_318,0x100,DAT_100deef4,0);
    uVar3 = 0;
    puVar7 = local_518;
    do {
      if ((*puVar7 & 1) == 0) {
        if ((*puVar7 & 2) != 0) {
          pbVar1 = (byte *)((int)&DAT_100df080 + uVar3 + 1);
          *pbVar1 = *pbVar1 | 0x20;
          uVar8 = *(undefined1 *)((int)local_318 + uVar3);
          goto LAB_1000cc53;
        }
        (&DAT_100def80)[uVar3] = 0;
      }
      else {
        pbVar1 = (byte *)((int)&DAT_100df080 + uVar3 + 1);
        *pbVar1 = *pbVar1 | 0x10;
        uVar8 = *(undefined1 *)((int)local_218 + uVar3);
LAB_1000cc53:
        (&DAT_100def80)[uVar3] = uVar8;
      }
      uVar3 = uVar3 + 1;
      puVar7 = puVar7 + 1;
    } while (uVar3 < 0x100);
  }
  else {
    uVar3 = 0;
    do {
      if ((uVar3 < 0x41) || (0x5a < uVar3)) {
        if ((0x60 < uVar3) && (uVar3 < 0x7b)) {
          pbVar1 = (byte *)((int)&DAT_100df080 + uVar3 + 1);
          *pbVar1 = *pbVar1 | 0x20;
          cVar4 = (char)uVar3 + -0x20;
          goto LAB_1000cc9d;
        }
        (&DAT_100def80)[uVar3] = 0;
      }
      else {
        pbVar1 = (byte *)((int)&DAT_100df080 + uVar3 + 1);
        *pbVar1 = *pbVar1 | 0x10;
        cVar4 = (char)uVar3 + ' ';
LAB_1000cc9d:
        (&DAT_100def80)[uVar3] = cVar4;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x100);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000cccc gap_routine_1000cccc
 * Signature and identifiers may be inferred. Body: 1000cccc-1000ccdb
 * Decompiler message: 
 */

uint gap_routine_1000cccc(void)

{
  return -(uint)(DAT_100def7c != 0) & DAT_100deef4;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ccdc FUN_1000ccdc
 * Signature and identifiers may be inferred. Body: 1000ccdc-1000ccf7
 * Decompiler message: 
 */

void FUN_1000ccdc(void)

{
  if (DAT_100e0650 == 0) {
    FUN_1000c8f4(-3);
    DAT_100e0650 = 1;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000cd00 FUN_1000cd00
 * Signature and identifiers may be inferred. Body: 1000cd00-1000cd5a;1000cd5c-1000cd62;1000cd70-1000cd98;1000cd9c-1000cdbe;1000cdc0-1000cdd8;1000cdfc-1000ce45;1000ce58-1000ce5e;1000ce60-1000ce6a;1000ce6c-1000ce7c;1000ce80-1000ce96;1000ce98-1000cebd;1000cec0-1000cec8;1000cecc-1000ceea;1000cef8-1000cf14;1000cf18-1000cf3e;1000cf40-1000cf70;1000cf94-1000cfdd;1000cff0-1000cff6;1000cff8-1000d004;1000d008-1000d01a;1000d01c-1000d034
 * Decompiler message: 
 */

undefined4 * __cdecl FUN_1000cd00(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if ((param_2 < param_1) && (param_1 < (undefined4 *)(param_3 + (int)param_2))) {
    puVar3 = (undefined4 *)((param_3 - 4) + (int)param_2);
    puVar4 = (undefined4 *)((param_3 - 4) + (int)param_1);
    if (((uint)puVar4 & 3) == 0) {
      uVar1 = param_3 >> 2;
      uVar2 = param_3 & 3;
      if (7 < uVar1) {
        for (; uVar1 != 0; uVar1 = uVar1 - 1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + -1;
          puVar4 = puVar4 + -1;
        }
        switch(uVar2) {
        case 0:
          return param_1;
        case 2:
          goto switchD_1000ceb7_caseD_2;
        case 3:
          goto switchD_1000ceb7_caseD_3;
        }
        goto switchD_1000ceb7_caseD_1;
      }
    }
    else {
      switch(param_3) {
      case 0:
        goto switchD_1000ceb7_caseD_0;
      case 1:
        goto switchD_1000ceb7_caseD_1;
      case 2:
        goto switchD_1000ceb7_caseD_2;
      case 3:
        goto switchD_1000ceb7_caseD_3;
      default:
        uVar1 = param_3 - ((uint)puVar4 & 3);
        switch((uint)puVar4 & 3) {
        case 1:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          puVar3 = (undefined4 *)((int)puVar3 + -1);
          uVar1 = uVar1 >> 2;
          puVar4 = (undefined4 *)((int)puVar4 - 1);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_1000ceb7_caseD_2;
            case 3:
              goto switchD_1000ceb7_caseD_3;
            }
            goto switchD_1000ceb7_caseD_1;
          }
          break;
        case 2:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          puVar3 = (undefined4 *)((int)puVar3 + -2);
          puVar4 = (undefined4 *)((int)puVar4 - 2);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_1000ceb7_caseD_2;
            case 3:
              goto switchD_1000ceb7_caseD_3;
            }
            goto switchD_1000ceb7_caseD_1;
          }
          break;
        case 3:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
          puVar3 = (undefined4 *)((int)puVar3 + -3);
          puVar4 = (undefined4 *)((int)puVar4 - 3);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_1000ceb7_caseD_2;
            case 3:
              goto switchD_1000ceb7_caseD_3;
            }
            goto switchD_1000ceb7_caseD_1;
          }
        }
      }
    }
    switch(uVar1) {
    case 7:
      puVar4[7 - uVar1] = puVar3[7 - uVar1];
    case 6:
      puVar4[6 - uVar1] = puVar3[6 - uVar1];
    case 5:
      puVar4[5 - uVar1] = puVar3[5 - uVar1];
    case 4:
      puVar4[4 - uVar1] = puVar3[4 - uVar1];
    case 3:
      puVar4[3 - uVar1] = puVar3[3 - uVar1];
    case 2:
      puVar4[2 - uVar1] = puVar3[2 - uVar1];
    case 1:
      puVar4[1 - uVar1] = puVar3[1 - uVar1];
      puVar3 = puVar3 + -uVar1;
      puVar4 = puVar4 + -uVar1;
    }
    switch(uVar2) {
    case 1:
switchD_1000ceb7_caseD_1:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      return param_1;
    case 2:
switchD_1000ceb7_caseD_2:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      return param_1;
    case 3:
switchD_1000ceb7_caseD_3:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
      return param_1;
    }
switchD_1000ceb7_caseD_0:
    return param_1;
  }
  puVar3 = param_1;
  if (((uint)param_1 & 3) == 0) {
    uVar1 = param_3 >> 2;
    uVar2 = param_3 & 3;
    if (7 < uVar1) {
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar3 = *param_2;
        param_2 = param_2 + 1;
        puVar3 = puVar3 + 1;
      }
      switch(uVar2) {
      case 0:
        return param_1;
      case 2:
        goto switchD_1000cd35_caseD_2;
      case 3:
        goto switchD_1000cd35_caseD_3;
      }
      goto switchD_1000cd35_caseD_1;
    }
  }
  else {
    switch(param_3) {
    case 0:
      goto switchD_1000cd35_caseD_0;
    case 1:
      goto switchD_1000cd35_caseD_1;
    case 2:
      goto switchD_1000cd35_caseD_2;
    case 3:
      goto switchD_1000cd35_caseD_3;
    default:
      uVar1 = (param_3 - 4) + ((uint)param_1 & 3);
      switch((uint)param_1 & 3) {
      case 1:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 2) = *(undefined1 *)((int)param_2 + 2);
        param_2 = (undefined4 *)((int)param_2 + 3);
        puVar3 = (undefined4 *)((int)param_1 + 3);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_1000cd35_caseD_2;
          case 3:
            goto switchD_1000cd35_caseD_3;
          }
          goto switchD_1000cd35_caseD_1;
        }
        break;
      case 2:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        param_2 = (undefined4 *)((int)param_2 + 2);
        puVar3 = (undefined4 *)((int)param_1 + 2);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_1000cd35_caseD_2;
          case 3:
            goto switchD_1000cd35_caseD_3;
          }
          goto switchD_1000cd35_caseD_1;
        }
        break;
      case 3:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        param_2 = (undefined4 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        puVar3 = (undefined4 *)((int)param_1 + 1);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_1000cd35_caseD_2;
          case 3:
            goto switchD_1000cd35_caseD_3;
          }
          goto switchD_1000cd35_caseD_1;
        }
      }
    }
  }
  switch(uVar1) {
  case 7:
    puVar3[uVar1 - 7] = param_2[uVar1 - 7];
  case 6:
    puVar3[uVar1 - 6] = param_2[uVar1 - 6];
  case 5:
    puVar3[uVar1 - 5] = param_2[uVar1 - 5];
  case 4:
    puVar3[uVar1 - 4] = param_2[uVar1 - 4];
  case 3:
    puVar3[uVar1 - 3] = param_2[uVar1 - 3];
  case 2:
    puVar3[uVar1 - 2] = param_2[uVar1 - 2];
  case 1:
    puVar3[uVar1 - 1] = param_2[uVar1 - 1];
    param_2 = param_2 + uVar1;
    puVar3 = puVar3 + uVar1;
  }
  switch(uVar2) {
  case 1:
switchD_1000cd35_caseD_1:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    return param_1;
  case 2:
switchD_1000cd35_caseD_2:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    return param_1;
  case 3:
switchD_1000cd35_caseD_3:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)param_2 + 2);
    return param_1;
  }
switchD_1000cd35_caseD_0:
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d035 FUN_1000d035
 * Signature and identifiers may be inferred. Body: 1000d035-1000d0bd
 * Decompiler message: 
 */

int __cdecl FUN_1000d035(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_100ded28 == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_100ded28 = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_100ded28 != (FARPROC)0x0) {
        DAT_100ded2c = GetProcAddress(hModule,"GetActiveWindow");
        DAT_100ded30 = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_1000d084;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_1000d084:
    if (DAT_100ded2c != (FARPROC)0x0) {
      iVar1 = (*DAT_100ded2c)();
      if ((iVar1 != 0) && (DAT_100ded30 != (FARPROC)0x0)) {
        iVar1 = (*DAT_100ded30)(iVar1);
      }
    }
    iVar1 = (*DAT_100ded28)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d0c0 _strncpy
 * Signature and identifiers may be inferred. Body: 1000d0c0-1000d1bd
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strncpy
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

char * __cdecl _strncpy(char *_Dest,char *_Source,size_t _Count)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  uint *puVar5;
  
  if (_Count == 0) {
    return _Dest;
  }
  puVar5 = (uint *)_Dest;
  if (((uint)_Source & 3) != 0) {
    while( true ) {
      uVar4 = *(uint *)_Source;
      _Source = (char *)((int)_Source + 1);
      *(char *)puVar5 = (char)uVar4;
      puVar5 = (uint *)((int)puVar5 + 1);
      _Count = _Count - 1;
      if (_Count == 0) {
        return _Dest;
      }
      if ((char)uVar4 == '\0') break;
      if (((uint)_Source & 3) == 0) {
        uVar4 = _Count >> 2;
        goto joined_r0x1000d0fe;
      }
    }
    do {
      if (((uint)puVar5 & 3) == 0) {
        uVar4 = _Count >> 2;
        cVar3 = '\0';
        if (uVar4 == 0) goto LAB_1000d13b;
        goto LAB_1000d1a9;
      }
      *(char *)puVar5 = '\0';
      puVar5 = (uint *)((int)puVar5 + 1);
      _Count = _Count - 1;
    } while (_Count != 0);
    return _Dest;
  }
  uVar4 = _Count >> 2;
  if (uVar4 != 0) {
    do {
      uVar1 = *(uint *)_Source;
      uVar2 = *(uint *)_Source;
      _Source = (char *)((int)_Source + 4);
      if (((uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff) & 0x81010100) != 0) {
        if ((char)uVar2 == '\0') {
          *puVar5 = 0;
joined_r0x1000d1a5:
          while( true ) {
            uVar4 = uVar4 - 1;
            puVar5 = puVar5 + 1;
            if (uVar4 == 0) break;
LAB_1000d1a9:
            *puVar5 = 0;
          }
          cVar3 = '\0';
          _Count = _Count & 3;
          if (_Count != 0) goto LAB_1000d13b;
          return _Dest;
        }
        if ((char)(uVar2 >> 8) == '\0') {
          *puVar5 = uVar2 & 0xff;
          goto joined_r0x1000d1a5;
        }
        if ((uVar2 & 0xff0000) == 0) {
          *puVar5 = uVar2 & 0xffff;
          goto joined_r0x1000d1a5;
        }
        if ((uVar2 & 0xff000000) == 0) {
          *puVar5 = uVar2;
          goto joined_r0x1000d1a5;
        }
      }
      *puVar5 = uVar2;
      puVar5 = puVar5 + 1;
      uVar4 = uVar4 - 1;
joined_r0x1000d0fe:
    } while (uVar4 != 0);
    _Count = _Count & 3;
    if (_Count == 0) {
      return _Dest;
    }
  }
  do {
    cVar3 = (char)*(uint *)_Source;
    _Source = (char *)((int)_Source + 1);
    *(char *)puVar5 = cVar3;
    puVar5 = (uint *)((int)puVar5 + 1);
    if (cVar3 == '\0') {
      while (_Count = _Count - 1, _Count != 0) {
LAB_1000d13b:
        *(char *)puVar5 = cVar3;
        puVar5 = (uint *)((int)puVar5 + 1);
      }
      return _Dest;
    }
    _Count = _Count - 1;
  } while (_Count != 0);
  return _Dest;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d1be FUN_1000d1be
 * Signature and identifiers may be inferred. Body: 1000d1be-1000d33f
 * Decompiler message: 
 */

int __cdecl FUN_1000d1be(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  DWORD *pDVar5;
  undefined4 *puVar6;
  uint uVar7;
  BOOL BVar8;
  DWORD DVar9;
  
  if ((param_2 != 4) && (param_2 != 3)) {
    if ((param_1 == 2) || (((param_1 == 0x15 || (param_1 == 0x16)) || (param_1 == 0xf)))) {
      FUN_10009fed(1);
      if (((param_1 == 2) || (param_1 == 0x15)) && (DAT_100ded44 == 0)) {
        BVar8 = SetConsoleCtrlHandler(explicit_callback_body_1000d340,1);
        if (BVar8 != 1) {
          DVar9 = GetLastError();
          pDVar5 = FUN_1000e941();
          *pDVar5 = DVar9;
          FUN_1000a04e(1);
          goto LAB_1000d2f4;
        }
        DAT_100ded44 = 1;
      }
      iVar4 = DAT_100ded40;
      iVar3 = DAT_100ded3c;
      iVar2 = DAT_100ded38;
      iVar1 = DAT_100ded34;
      if (param_1 == 2) {
        DAT_100ded34 = param_2;
        param_2 = iVar1;
      }
      else if (param_1 == 0xf) {
        DAT_100ded40 = param_2;
        param_2 = iVar4;
      }
      else if (param_1 == 0x15) {
        DAT_100ded38 = param_2;
        param_2 = iVar2;
      }
      else if (param_1 == 0x16) {
        DAT_100ded3c = param_2;
        param_2 = iVar3;
      }
      FUN_1000a04e(1);
      return param_2;
    }
    if (((param_1 == 8) || (param_1 == 4)) || (param_1 == 0xb)) {
      pDVar5 = FUN_1000a40f();
      if ((undefined *)pDVar5[0x14] == &DAT_10020f60) {
        puVar6 = _malloc(DAT_10020fe0);
        pDVar5[0x14] = (DWORD)puVar6;
        if (puVar6 == (undefined4 *)0x0) goto LAB_1000d2f4;
        FUN_1000cd00(puVar6,(undefined4 *)&DAT_10020f60,DAT_10020fe0);
      }
      uVar7 = FUN_1000d524(param_1,pDVar5[0x14]);
      if (uVar7 != 0) {
        iVar1 = *(int *)(uVar7 + 8);
        do {
          if (*(int *)(uVar7 + 4) != param_1) {
            return iVar1;
          }
          *(int *)(uVar7 + 8) = param_2;
          uVar7 = uVar7 + 0xc;
        } while (uVar7 < pDVar5[0x14] + DAT_10020fe4 * 0xc);
        return iVar1;
      }
    }
  }
LAB_1000d2f4:
  pDVar5 = FUN_1000e938();
  *pDVar5 = 0x16;
  return -1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d340 explicit_callback_body_1000d340
 * Signature and identifiers may be inferred. Body: 1000d340-1000d3a1
 * Decompiler message: 
 */

undefined4 explicit_callback_body_1000d340(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  code *pcVar3;
  undefined4 uVar4;
  
  uVar2 = 1;
  FUN_10009fed(1);
  if (param_1 == 0) {
    puVar1 = &DAT_100ded34;
    uVar4 = 2;
    pcVar3 = DAT_100ded34;
  }
  else {
    puVar1 = &DAT_100ded38;
    uVar4 = 0x15;
    pcVar3 = DAT_100ded38;
  }
  if (pcVar3 == (code *)0x0) {
    FUN_1000a04e(1);
    uVar2 = 0;
  }
  else if (pcVar3 == (code *)0x1) {
    FUN_1000a04e(1);
  }
  else {
    *puVar1 = 0;
    FUN_1000a04e(1);
    (*pcVar3)(uVar4);
  }
  return uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d3a2 FUN_1000d3a2
 * Signature and identifiers may be inferred. Body: 1000d3a2-1000d523
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000d3a2(DWORD *param_1)

{
  bool bVar1;
  DWORD *pDVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *puVar7;
  DWORD local_10;
  DWORD local_c;
  
  bVar1 = false;
  if (param_1 == (DWORD *)0x2) {
    puVar7 = &DAT_100ded34;
    pcVar6 = DAT_100ded34;
LAB_1000d428:
    bVar1 = true;
    FUN_10009fed(1);
    pDVar2 = param_1;
  }
  else {
    if (((param_1 != (DWORD *)0x4) && (param_1 != (DWORD *)&DAT_00000008)) &&
       (param_1 != (DWORD *)0xb)) {
      if (param_1 == (DWORD *)0xf) {
        puVar7 = &DAT_100ded40;
        pcVar6 = DAT_100ded40;
      }
      else if (param_1 == (DWORD *)0x15) {
        puVar7 = &DAT_100ded38;
        pcVar6 = DAT_100ded38;
      }
      else {
        if (param_1 != (DWORD *)0x16) {
          return 0xffffffff;
        }
        puVar7 = &DAT_100ded3c;
        pcVar6 = DAT_100ded3c;
      }
      goto LAB_1000d428;
    }
    pDVar2 = FUN_1000a40f();
    uVar3 = FUN_1000d524((int)param_1,pDVar2[0x14]);
    puVar7 = (undefined4 *)(uVar3 + 8);
    pcVar6 = (code *)*puVar7;
  }
  if (pcVar6 == (code *)0x1) {
    if (!bVar1) {
      return 0;
    }
    FUN_1000a04e(1);
    return 0;
  }
  if (pcVar6 == (code *)0x0) {
    if (bVar1) {
      FUN_1000a04e(1);
    }
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (((param_1 == (DWORD *)&DAT_00000008) || (param_1 == (DWORD *)0xb)) ||
     (param_1 == (DWORD *)0x4)) {
    local_c = pDVar2[0x15];
    pDVar2[0x15] = 0;
    if (param_1 == (DWORD *)&DAT_00000008) {
      local_10 = pDVar2[0x16];
      pDVar2[0x16] = 0x8c;
      goto LAB_1000d49c;
    }
  }
  else {
LAB_1000d49c:
    if (param_1 == (DWORD *)&DAT_00000008) {
      if (DAT_10020fd8 < DAT_10020fdc + DAT_10020fd8) {
        iVar4 = DAT_10020fd8 * 0xc;
        iVar5 = DAT_10020fd8;
        do {
          iVar4 = iVar4 + 0xc;
          *(undefined4 *)((pDVar2[0x14] - 4) + iVar4) = 0;
          iVar5 = iVar5 + 1;
        } while (iVar5 < DAT_10020fdc + DAT_10020fd8);
      }
      goto LAB_1000d4da;
    }
  }
  *puVar7 = 0;
LAB_1000d4da:
  if (bVar1) {
    FUN_1000a04e(1);
  }
  if (param_1 == (DWORD *)&DAT_00000008) {
    (*pcVar6)(8,pDVar2[0x16]);
  }
  else {
    (*pcVar6)(param_1);
    if ((param_1 != (DWORD *)0xb) && (param_1 != (DWORD *)0x4)) {
      return 0;
    }
  }
  pDVar2[0x15] = local_c;
  if (param_1 == (DWORD *)&DAT_00000008) {
    pDVar2[0x16] = local_10;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d524 FUN_1000d524
 * Signature and identifiers may be inferred. Body: 1000d524-1000d560
 * Decompiler message: 
 */

uint __cdecl FUN_1000d524(int param_1,uint param_2)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = param_2;
  if (*(int *)(param_2 + 4) != param_1) {
    uVar3 = param_2;
    do {
      uVar2 = uVar3 + 0xc;
      if (param_2 + DAT_10020fe4 * 0xc <= uVar2) break;
      piVar1 = (int *)(uVar3 + 0x10);
      uVar3 = uVar2;
    } while (*piVar1 != param_1);
  }
  if ((param_2 + DAT_10020fe4 * 0xc <= uVar2) || (*(int *)(uVar2 + 4) != param_1)) {
    uVar2 = 0;
  }
  return uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d573 FUN_1000d573
 * Signature and identifiers may be inferred. Body: 1000d573-1000d66b;1000d677-1000d6bb
 * Decompiler message: 
 */

BOOL __cdecl
FUN_1000d573(DWORD param_1,LPCSTR param_2,int param_3,LPWORD param_4,UINT param_5,LCID param_6,
            int param_7)

{
  undefined1 *puVar1;
  BOOL BVar2;
  int iVar3;
  WORD local_20 [2];
  undefined1 *local_1c;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019d70;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffc8;
  iVar3 = DAT_100ded48;
  ExceptionList = &local_14;
  puVar1 = &stack0xffffffc8;
  if (DAT_100ded48 == 0) {
    ExceptionList = &local_14;
    BVar2 = GetStringTypeW(1,L"",1,local_20);
    iVar3 = 1;
    puVar1 = local_1c;
    if (BVar2 == 0) {
      BVar2 = GetStringTypeA(0,1,"",1,local_20);
      if (BVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      iVar3 = 2;
      puVar1 = local_1c;
    }
  }
  local_1c = puVar1;
  DAT_100ded48 = iVar3;
  if (DAT_100ded48 != 2) {
    if (DAT_100ded48 == 1) {
      if (param_5 == 0) {
        param_5 = DAT_100ded70;
      }
      iVar3 = MultiByteToWideChar(param_5,(-(uint)(param_7 != 0) & 8) + 1,param_2,param_3,
                                  (LPWSTR)0x0,0);
      if (iVar3 != 0) {
        local_8 = 0;
        FUN_1000c610();
        local_1c = &stack0xffffffc8;
        _memset(&stack0xffffffc8,0,iVar3 * 2);
        local_8 = 0xffffffff;
        if ((&stack0x00000000 != (undefined1 *)0x38) &&
           (iVar3 = MultiByteToWideChar(param_5,1,param_2,param_3,(LPWSTR)&stack0xffffffc8,iVar3),
           iVar3 != 0)) {
          BVar2 = GetStringTypeW(param_1,(LPCWSTR)&stack0xffffffc8,iVar3,param_4);
          ExceptionList = local_14;
          return BVar2;
        }
      }
    }
    ExceptionList = local_14;
    return 0;
  }
  if (param_6 == 0) {
    param_6 = DAT_100ded60;
  }
  BVar2 = GetStringTypeA(param_6,param_1,param_2,param_3,param_4);
  ExceptionList = local_14;
  return BVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d6bc FUN_1000d6bc
 * Signature and identifiers may be inferred. Body: 1000d6bc-1000d901
 * Decompiler message: 
 */

uint * __cdecl FUN_1000d6bc(int param_1,uint *param_2)

{
  uint *puVar1;
  byte *pbVar2;
  size_t sVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  undefined **ppuVar7;
  undefined4 *puVar8;
  uint local_8c [33];
  size_t local_8;
  
  iVar6 = 0;
  if ((param_1 < 0) || (5 < param_1)) {
    return (uint *)0x0;
  }
  FUN_10009fed(0x13);
  DAT_100deee0 = DAT_100deee0 + 1;
  while (DAT_100deef0 != 0) {
    Sleep(1);
  }
  if (param_1 == 0) {
    local_8 = 1;
    param_1 = 0;
    if (param_2 == (uint *)0x0) {
LAB_1000d8e2:
      puVar1 = FUN_1000da1d();
    }
    else {
      if ((((char)*param_2 == 'L') && (*(char *)((int)param_2 + 1) == 'C')) &&
         (*(char *)((int)param_2 + 2) == '_')) {
        pbVar2 = FUN_1000fd10((byte *)param_2,&DAT_10019dc0);
        puVar1 = param_2;
        while (((pbVar2 != (byte *)0x0 && (local_8 = (int)pbVar2 - (int)puVar1, local_8 != 0)) &&
               (*pbVar2 != 0x3b))) {
          param_2 = (uint *)0x1;
          ppuVar7 = &PTR_s_LC_COLLATE_100211fc;
          do {
            iVar6 = _strncmp(*ppuVar7,(char *)puVar1,local_8);
            if ((iVar6 == 0) && (sVar3 = _strlen(*ppuVar7), local_8 == sVar3)) break;
            param_2 = (uint *)((int)param_2 + 1);
            ppuVar7 = ppuVar7 + 3;
          } while ((int)ppuVar7 < 0x1002122d);
          pbVar2 = pbVar2 + 1;
          sVar3 = FUN_1000fcd0(pbVar2,&DAT_10019dbc);
          if ((sVar3 == 0) && (*pbVar2 != 0x3b)) break;
          if ((int)param_2 < 6) {
            _strncpy((char *)local_8c,(char *)pbVar2,sVar3);
            *(undefined1 *)((int)local_8c + sVar3) = 0;
            iVar6 = FUN_1000d902((int)param_2,local_8c);
            if (iVar6 != 0) {
              param_1 = param_1 + 1;
            }
          }
          if ((pbVar2[sVar3] == 0) || (puVar1 = (uint *)(pbVar2 + sVar3 + 1), (byte)*puVar1 == 0))
          goto LAB_1000d84c;
          pbVar2 = FUN_1000fd10((byte *)puVar1,&DAT_10019dc0);
        }
        FUN_1000a04e(0x13);
        puVar1 = (uint *)0x0;
        goto LAB_1000d8f1;
      }
      puVar4 = FUN_1000dad6(param_2,local_8c,(undefined4 *)0x0,(undefined4 *)0x0);
      puVar1 = (uint *)0x0;
      if (puVar4 != (uint *)0x0) {
        puVar8 = &DAT_100211f4;
        do {
          if ((undefined **)puVar8 != &DAT_100211f4) {
            iVar5 = _strcmp((char *)local_8c,(char *)*puVar8);
            if ((iVar5 == 0) || (iVar5 = FUN_1000d902(iVar6,local_8c), iVar5 != 0)) {
              param_1 = param_1 + 1;
            }
            else {
              local_8 = 0;
            }
          }
          puVar8 = puVar8 + 3;
          iVar6 = iVar6 + 1;
        } while ((int)puVar8 < 0x10021231);
        if (local_8 == 0) {
LAB_1000d84c:
          if (param_1 != 0) goto LAB_1000d8e2;
          puVar1 = (uint *)0x0;
        }
        else {
          puVar1 = FUN_1000da1d();
          FUN_100073e0(DAT_100211f4);
          DAT_100211f4 = (undefined *)0x0;
        }
      }
    }
  }
  else if (param_2 == (uint *)0x0) {
    puVar1 = (uint *)(&DAT_100211f4)[param_1 * 3];
  }
  else {
    puVar1 = (uint *)FUN_1000d902(param_1,param_2);
  }
  FUN_1000a04e(0x13);
LAB_1000d8f1:
  DAT_100deee0 = DAT_100deee0 + -1;
  return puVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d902 FUN_1000d902
 * Signature and identifiers may be inferred. Body: 1000d902-1000da1c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_1000d902(int param_1,uint *param_2)

{
  uint *puVar1;
  undefined *puVar2;
  uint *puVar3;
  size_t sVar4;
  uint *puVar5;
  int iVar6;
  uint local_a8 [33];
  undefined4 local_24 [2];
  undefined4 local_1c;
  uint local_18;
  ushort local_14 [4];
  undefined4 *local_c;
  undefined4 local_8;
  
  puVar3 = FUN_1000dad6(param_2,local_a8,(undefined4 *)local_14,&local_1c);
  if (puVar3 != (uint *)0x0) {
    sVar4 = _strlen((char *)local_a8);
    puVar3 = _malloc(sVar4 + 1);
    if (puVar3 != (uint *)0x0) {
      puVar1 = (uint *)(&DAT_100ded58 + param_1 * 4);
      puVar2 = (undefined *)(&DAT_100211f4)[param_1 * 3];
      local_18 = *puVar1;
      local_c = (undefined4 *)(&DAT_100ded98 + param_1 * 6);
      FUN_1000cd00(local_24,local_c,6);
      local_8 = DAT_100ded70;
      puVar5 = FUN_1000b6f0(puVar3,local_a8);
      (&DAT_100211f4)[param_1 * 3] = puVar5;
      *puVar1 = (uint)local_14[0];
      FUN_1000cd00(local_c,(undefined4 *)local_14,6);
      if (param_1 == 2) {
        DAT_100ded70 = local_1c;
      }
      if (param_1 == 1) {
        _DAT_100ded74 = local_1c;
      }
      iVar6 = (**(code **)(&DAT_100211f8 + param_1 * 0xc))();
      if (iVar6 == 0) {
        if (puVar2 != &DAT_100210e0) {
          FUN_100073e0(puVar2);
        }
        return (&DAT_100211f4)[param_1 * 3];
      }
      (&DAT_100211f4)[param_1 * 3] = puVar2;
      FUN_100073e0((undefined *)puVar3);
      *puVar1 = local_18;
      DAT_100ded70 = local_8;
    }
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000da1d FUN_1000da1d
 * Signature and identifiers may be inferred. Body: 1000da1d-1000dad5
 * Decompiler message: 
 */

uint * FUN_1000da1d(void)

{
  bool bVar1;
  int iVar2;
  undefined **ppuVar3;
  undefined **ppuVar4;
  
  bVar1 = true;
  if (DAT_100211f4 == (uint *)0x0) {
    DAT_100211f4 = _malloc(0x351);
  }
  *(undefined1 *)DAT_100211f4 = 0;
  FUN_1000dbf1(DAT_100211f4,3);
  ppuVar3 = &PTR_DAT_10021200;
  do {
    FUN_1000b700(DAT_100211f4,(uint *)&DAT_10019dbc);
    ppuVar4 = ppuVar3 + 3;
    iVar2 = _strcmp(*ppuVar3,ppuVar3[3]);
    if (iVar2 != 0) {
      bVar1 = false;
    }
    FUN_1000dbf1(DAT_100211f4,3);
    ppuVar3 = ppuVar4;
  } while ((int)ppuVar4 < 0x10021230);
  if (!bVar1) {
    return DAT_100211f4;
  }
  FUN_100073e0((undefined *)DAT_100211f4);
  DAT_100211f4 = (uint *)0x0;
  return (uint *)PTR_DAT_1002120c;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dad6 FUN_1000dad6
 * Signature and identifiers may be inferred. Body: 1000dad6-1000dbed
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * __cdecl FUN_1000dad6(uint *param_1,uint *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int iVar1;
  uint *puVar2;
  uint local_8c [34];
  
  if (param_1 == (uint *)0x0) {
LAB_1000db7c:
    puVar2 = (uint *)0x0;
  }
  else {
    if (((char)*param_1 == 'C') && (*(char *)((int)param_1 + 1) == '\0')) {
      *(undefined1 *)((int)param_2 + 1) = 0;
      *(undefined1 *)param_2 = 0x43;
      if (param_3 != (undefined4 *)0x0) {
        *(undefined2 *)param_3 = 0;
        *(undefined2 *)((int)param_3 + 2) = 0;
        *(undefined2 *)(param_3 + 1) = 0;
      }
      if (param_4 == (undefined4 *)0x0) {
        return param_2;
      }
      *param_4 = 0;
      return param_2;
    }
    iVar1 = _strcmp(&DAT_10021168,(char *)param_1);
    if ((iVar1 != 0) && (iVar1 = _strcmp(&DAT_100210e4,(char *)param_1), iVar1 != 0)) {
      puVar2 = param_1;
      iVar1 = FUN_1000dc16((char *)local_8c,(byte *)param_1);
      if ((iVar1 != 0) ||
         (iVar1 = FUN_1000fd4a(puVar2,(char *)local_8c,(undefined2 *)&DAT_100ded4c,(int)local_8c),
         iVar1 == 0)) goto LAB_1000db7c;
      _DAT_100ded54 = (uint)DAT_100ded50;
      FUN_1000dce2((uint *)&DAT_10021168,local_8c);
      if ((char)*param_1 == '\0') {
        param_1 = (uint *)&DAT_10021168;
      }
      FUN_1000b6f0((uint *)&DAT_100210e4,param_1);
    }
    if (param_3 != (undefined4 *)0x0) {
      FUN_1000cd00(param_3,(undefined4 *)&DAT_100ded4c,6);
    }
    if (param_4 != (undefined4 *)0x0) {
      FUN_1000cd00(param_4,(undefined4 *)&DAT_100ded54,4);
    }
    FUN_1000b6f0(param_2,(uint *)&DAT_10021168);
    puVar2 = (uint *)&DAT_10021168;
  }
  return puVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dbf1 FUN_1000dbf1
 * Signature and identifiers may be inferred. Body: 1000dbf1-1000dc15
 * Decompiler message: 
 */

void __cdecl FUN_1000dbf1(uint *param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  if (0 < param_2) {
    piVar2 = &param_2;
    iVar3 = param_2;
    do {
      piVar1 = piVar2 + 1;
      piVar2 = piVar2 + 1;
      FUN_1000b700(param_1,(uint *)*piVar1);
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dc16 FUN_1000dc16
 * Signature and identifiers may be inferred. Body: 1000dc16-1000dce1
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000dc16(char *param_1,byte *param_2)

{
  byte bVar1;
  size_t _Count;
  byte *_Source;
  char *_Dest;
  
  _Source = param_2;
  _memset(param_1,0,0x88);
  if (*param_2 != 0) {
    if ((*param_2 != 0x2e) || (param_2[1] == 0)) {
      param_2 = (byte *)0x0;
      while( true ) {
        _Count = FUN_1000fcd0(_Source,&DAT_10019dc8);
        if (_Count == 0) {
          return 0xffffffff;
        }
        bVar1 = _Source[_Count];
        if (param_2 == (byte *)0x0) {
          if (0x3f < (int)_Count) {
            return 0xffffffff;
          }
          _Dest = param_1;
          if (bVar1 == 0x2e) {
            return 0xffffffff;
          }
        }
        else if (param_2 == (byte *)0x1) {
          if (0x3f < (int)_Count) {
            return 0xffffffff;
          }
          if (bVar1 == 0x5f) {
            return 0xffffffff;
          }
          _Dest = param_1 + 0x40;
        }
        else {
          if (param_2 != (byte *)0x2) {
            return 0xffffffff;
          }
          if ((bVar1 != 0) && (bVar1 != 0x2c)) {
            return 0xffffffff;
          }
          _Dest = param_1 + 0x80;
        }
        _strncpy(_Dest,(char *)_Source,_Count);
        if (bVar1 == 0x2c) {
          return 0;
        }
        if (bVar1 == 0) break;
        param_2 = param_2 + 1;
        _Source = _Source + _Count + 1;
      }
      return 0;
    }
    FUN_1000b6f0((uint *)(param_1 + 0x80),(uint *)(param_2 + 1));
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dce2 FUN_1000dce2
 * Signature and identifiers may be inferred. Body: 1000dce2-1000dd34
 * Decompiler message: 
 */

void __cdecl FUN_1000dce2(uint *param_1,uint *param_2)

{
  FUN_1000b6f0(param_1,param_2);
  if ((char)param_2[0x10] != '\0') {
    FUN_1000dbf1(param_1,2);
  }
  if ((char)param_2[0x20] != '\0') {
    FUN_1000dbf1(param_1,2);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dd35 FUN_1000dd35
 * Signature and identifiers may be inferred. Body: 1000dd35-1000de44;1000de58-1000def8;1000df0b-1000df58
 * Decompiler message: 
 */

int __cdecl
FUN_1000dd35(LCID param_1,uint param_2,char *param_3,int param_4,LPWSTR param_5,int param_6,
            UINT param_7,int param_8)

{
  int iVar1;
  int iVar2;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019dd8;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (DAT_100ded78 == 0) {
    ExceptionList = &local_14;
    iVar1 = LCMapStringW(0,0x100,L"",1,(LPWSTR)0x0,0);
    if (iVar1 == 0) {
      iVar1 = LCMapStringA(0,0x100,"",1,(LPSTR)0x0,0);
      if (iVar1 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_100ded78 = 2;
    }
    else {
      DAT_100ded78 = 1;
    }
  }
  if (0 < param_4) {
    param_4 = FUN_1000df59(param_3,param_4);
  }
  if (DAT_100ded78 == 2) {
    iVar1 = LCMapStringA(param_1,param_2,param_3,param_4,(LPSTR)param_5,param_6);
    ExceptionList = local_14;
    return iVar1;
  }
  if (DAT_100ded78 == 1) {
    if (param_7 == 0) {
      param_7 = DAT_100ded70;
    }
    iVar1 = MultiByteToWideChar(param_7,(-(uint)(param_8 != 0) & 8) + 1,param_3,param_4,(LPWSTR)0x0,
                                0);
    if (iVar1 != 0) {
      local_8 = 0;
      FUN_1000c610();
      local_8 = 0xffffffff;
      if ((&stack0x00000000 != (undefined1 *)0x3c) &&
         (iVar2 = MultiByteToWideChar(param_7,1,param_3,param_4,(LPWSTR)&stack0xffffffc4,iVar1),
         iVar2 != 0)) {
        iVar2 = LCMapStringW(param_1,param_2,(LPCWSTR)&stack0xffffffc4,iVar1,(LPWSTR)0x0,0);
        if (iVar2 != 0) {
          if ((param_2 & 0x400) == 0) {
            local_8 = 1;
            FUN_1000c610();
            local_8 = 0xffffffff;
            if (&stack0x00000000 == (undefined1 *)0x3c) {
              ExceptionList = local_14;
              return 0;
            }
            iVar1 = LCMapStringW(param_1,param_2,(LPCWSTR)&stack0xffffffc4,iVar1,
                                 (LPWSTR)&stack0xffffffc4,iVar2);
            if (iVar1 == 0) {
              ExceptionList = local_14;
              return 0;
            }
            if (param_6 == 0) {
              param_6 = 0;
              param_5 = (LPWSTR)0x0;
            }
            iVar2 = WideCharToMultiByte(param_7,0x220,(LPCWSTR)&stack0xffffffc4,iVar2,(LPSTR)param_5
                                        ,param_6,(LPCSTR)0x0,(LPBOOL)0x0);
            iVar1 = iVar2;
          }
          else {
            if (param_6 == 0) {
              ExceptionList = local_14;
              return iVar2;
            }
            if (param_6 < iVar2) {
              ExceptionList = local_14;
              return 0;
            }
            iVar1 = LCMapStringW(param_1,param_2,(LPCWSTR)&stack0xffffffc4,iVar1,param_5,param_6);
          }
          if (iVar1 != 0) {
            ExceptionList = local_14;
            return iVar2;
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000df59 FUN_1000df59
 * Signature and identifiers may be inferred. Body: 1000df59-1000df83
 * Decompiler message: 
 */

int __cdecl FUN_1000df59(char *param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = param_2;
  for (pcVar1 = param_1; (iVar2 != 0 && (iVar2 = iVar2 + -1, *pcVar1 != '\0')); pcVar1 = pcVar1 + 1)
  {
  }
  if (*pcVar1 != '\0') {
    return param_2;
  }
  return (int)pcVar1 - (int)param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000df84 FUN_1000df84
 * Signature and identifiers may be inferred. Body: 1000df84-1000dfa4
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000df84(uint param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  uVar1 = param_1 + param_2;
  if ((uVar1 < param_1) || (uVar1 < param_2)) {
    uVar2 = 1;
  }
  *param_3 = uVar1;
  return uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dfa5 ___add_12
 * Signature and identifiers may be inferred. Body: 1000dfa5-1000e002
 * Decompiler message: 
 */

/* Library Function - Single Match
    ___add_12
   
   Library: Visual Studio 2003 Release */

void __cdecl ___add_12(uint *param_1,uint *param_2)

{
  int iVar1;
  
  iVar1 = FUN_1000df84(*param_1,*param_2,param_1);
  if (iVar1 != 0) {
    iVar1 = FUN_1000df84(param_1[1],1,param_1 + 1);
    if (iVar1 != 0) {
      param_1[2] = param_1[2] + 1;
    }
  }
  iVar1 = FUN_1000df84(param_1[1],param_2[1],param_1 + 1);
  if (iVar1 != 0) {
    param_1[2] = param_1[2] + 1;
  }
  FUN_1000df84(param_1[2],param_2[2],param_1 + 2);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e003 FUN_1000e003
 * Signature and identifiers may be inferred. Body: 1000e003-1000e030
 * Decompiler message: 
 */

void __cdecl FUN_1000e003(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = *param_1;
  uVar2 = param_1[1];
  *param_1 = uVar1 * 2;
  param_1[1] = uVar2 * 2 | uVar1 >> 0x1f;
  param_1[2] = param_1[2] << 1 | uVar2 >> 0x1f;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e031 FUN_1000e031
 * Signature and identifiers may be inferred. Body: 1000e031-1000e05d
 * Decompiler message: 
 */

void __cdecl FUN_1000e031(uint *param_1)

{
  uint uVar1;
  
  uVar1 = param_1[1];
  param_1[1] = uVar1 >> 1 | param_1[2] << 0x1f;
  param_1[2] = param_1[2] >> 1;
  *param_1 = *param_1 >> 1 | uVar1 << 0x1f;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e05e FUN_1000e05e
 * Signature and identifiers may be inferred. Body: 1000e05e-1000e124
 * Decompiler message: 
 */

void __cdecl FUN_1000e05e(char *param_1,int param_2,uint *param_3)

{
  uint *puVar1;
  uint local_14;
  uint local_10;
  uint local_c;
  int local_8;
  
  puVar1 = param_3;
  local_8 = 0x404e;
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  if (param_2 != 0) {
    param_3 = (uint *)param_2;
    do {
      local_14 = *puVar1;
      local_10 = puVar1[1];
      local_c = puVar1[2];
      FUN_1000e003(puVar1);
      FUN_1000e003(puVar1);
      ___add_12(puVar1,&local_14);
      FUN_1000e003(puVar1);
      local_10 = 0;
      local_c = 0;
      local_14 = (uint)*param_1;
      ___add_12(puVar1,&local_14);
      param_1 = param_1 + 1;
      param_3 = (uint *)((int)param_3 + -1);
    } while (param_3 != (uint *)0x0);
  }
  while (puVar1[2] == 0) {
    puVar1[2] = puVar1[1] >> 0x10;
    local_8 = local_8 + 0xfff0;
    puVar1[1] = *puVar1 >> 0x10 | puVar1[1] << 0x10;
    *puVar1 = *puVar1 << 0x10;
  }
  while ((puVar1[2] & 0x8000) == 0) {
    FUN_1000e003(puVar1);
    local_8 = local_8 + 0xffff;
  }
  *(undefined2 *)((int)puVar1 + 10) = (undefined2)local_8;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e125 FUN_1000e125
 * Signature and identifiers may be inferred. Body: 1000e125-1000e5c5
 * Decompiler message: 
 */

undefined4 __thiscall
FUN_1000e125(void *this,ushort *param_1,int *param_2,byte *param_3,int param_4,int param_5,
            int param_6,int param_7)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  byte bVar6;
  byte *pbVar7;
  byte *pbVar8;
  int iVar9;
  byte *pbVar10;
  char local_60 [23];
  char local_49;
  ushort local_44;
  undefined2 uStack_42;
  undefined2 uStack_40;
  byte *local_3e;
  ushort local_3a;
  int local_34;
  int local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  byte *local_20;
  int local_1c;
  undefined4 local_18;
  int local_14;
  char *local_10;
  int local_c;
  uint local_8;
  
  local_10 = local_60;
  local_2c = 0;
  local_1c = 1;
  local_8 = 0;
  local_14 = 0;
  local_28 = 0;
  local_24 = 0;
  local_30 = 0;
  local_34 = 0;
  local_20 = (byte *)0x0;
  local_c = 0;
  local_18 = 0;
  pbVar8 = param_3;
  while( true ) {
    bVar6 = *pbVar8;
    this = (void *)CONCAT31((int3)((uint)this >> 8),bVar6);
    if ((((bVar6 != 0x20) && (bVar6 != 9)) && (bVar6 != 10)) && (bVar6 != 0xd)) break;
    pbVar8 = pbVar8 + 1;
  }
  iVar1 = 4;
  iVar9 = 0;
  iVar5 = local_14;
LAB_1000e17c:
  local_14 = iVar5;
  pbVar7 = pbVar8;
  iVar5 = 1;
  bVar6 = *pbVar7;
  pbVar8 = pbVar7 + 1;
  iVar2 = local_14;
  switch(iVar9) {
  case 0:
    if (('0' < (char)bVar6) && ((char)bVar6 < ':')) {
LAB_1000e199:
      local_14 = iVar2;
      iVar9 = 3;
      goto LAB_1000e3be;
    }
    if (bVar6 == DAT_10020a9c) goto LAB_1000e1a8;
    if (bVar6 == 0x2b) {
      local_2c = 0;
      iVar9 = 2;
      iVar5 = local_14;
    }
    else if (bVar6 == 0x2d) {
      local_2c = 0x8000;
      iVar9 = 2;
      iVar5 = local_14;
    }
    else {
      iVar9 = iVar5;
      iVar5 = local_14;
      if (bVar6 != 0x30) goto LAB_1000e498;
    }
    goto LAB_1000e17c;
  case 1:
    local_14 = 1;
    if (('0' < (char)bVar6) && (iVar2 = iVar5, (char)bVar6 < ':')) goto LAB_1000e199;
    iVar9 = iVar1;
    if (bVar6 != DAT_10020a9c) {
      iVar9 = iVar5;
      if ((bVar6 == 0x2b) || (iVar9 = local_14, bVar6 == 0x2d)) goto LAB_1000e22d;
      iVar9 = iVar5;
      local_14 = iVar5;
      if (bVar6 != 0x30) goto LAB_1000e206;
    }
    goto LAB_1000e17c;
  case 2:
    if (('0' < (char)bVar6) && ((char)bVar6 < ':')) goto LAB_1000e199;
    if (bVar6 == DAT_10020a9c) {
LAB_1000e1a8:
      iVar9 = 5;
      iVar5 = local_14;
    }
    else {
      iVar9 = iVar5;
      pbVar7 = param_3;
      iVar5 = local_14;
      if (bVar6 != 0x30) goto LAB_1000e49d;
    }
    goto LAB_1000e17c;
  case 3:
    local_14 = iVar5;
    while( true ) {
      if (DAT_10020a98 < 2) {
        uVar3 = (byte)PTR_DAT_10020aa4[(uint)bVar6 * 2] & 4;
        this = PTR_DAT_10020aa4;
      }
      else {
        pbVar7 = (byte *)0x4;
        uVar3 = FUN_1000af1a(this,(uint)bVar6,4);
        this = pbVar7;
      }
      if (uVar3 == 0) break;
      if (local_8 < 0x19) {
        local_8 = local_8 + 1;
        pcVar4 = local_10 + 1;
        *local_10 = bVar6 - 0x30;
        local_10 = pcVar4;
      }
      else {
        local_c = local_c + 1;
      }
      bVar6 = *pbVar8;
      pbVar8 = pbVar8 + 1;
    }
    iVar9 = iVar1;
    iVar5 = local_14;
    if (bVar6 != DAT_10020a9c) goto LAB_1000e31a;
    goto LAB_1000e17c;
  case 4:
    local_14 = 1;
    local_28 = 1;
    iVar9 = iVar5;
    if (local_8 == 0) {
      while (iVar5 = local_28, iVar9 = local_14, bVar6 == 0x30) {
        local_c = local_c + -1;
        bVar6 = *pbVar8;
        pbVar8 = pbVar8 + 1;
      }
    }
    while( true ) {
      local_14 = iVar9;
      local_28 = iVar5;
      if (DAT_10020a98 < 2) {
        uVar3 = (byte)PTR_DAT_10020aa4[(uint)bVar6 * 2] & 4;
        this = PTR_DAT_10020aa4;
      }
      else {
        pbVar7 = (byte *)0x4;
        uVar3 = FUN_1000af1a(this,(uint)bVar6,4);
        this = pbVar7;
      }
      if (uVar3 == 0) break;
      if (local_8 < 0x19) {
        local_8 = local_8 + 1;
        local_c = local_c + -1;
        pcVar4 = local_10 + 1;
        *local_10 = bVar6 - 0x30;
        local_10 = pcVar4;
      }
      bVar6 = *pbVar8;
      pbVar8 = pbVar8 + 1;
      iVar5 = local_28;
      iVar9 = local_14;
    }
LAB_1000e31a:
    iVar9 = local_14;
    if ((bVar6 == 0x2b) || (bVar6 == 0x2d)) {
LAB_1000e22d:
      local_14 = iVar9;
      iVar9 = 0xb;
      pbVar8 = pbVar8 + -1;
      iVar5 = local_14;
    }
    else {
LAB_1000e206:
      if (((char)bVar6 < 'D') ||
         (('E' < (char)bVar6 && (((char)bVar6 < 'd' || ('e' < (char)bVar6)))))) goto LAB_1000e498;
      iVar9 = 6;
      iVar5 = local_14;
    }
    goto LAB_1000e17c;
  case 5:
    local_28 = iVar5;
    if (DAT_10020a98 < 2) {
      uVar3 = (byte)PTR_DAT_10020aa4[(uint)bVar6 * 2] & 4;
      this = PTR_DAT_10020aa4;
    }
    else {
      pbVar7 = (byte *)0x4;
      uVar3 = FUN_1000af1a(this,(uint)bVar6,4);
      this = pbVar7;
    }
    iVar9 = iVar1;
    pbVar7 = param_3;
    if (uVar3 != 0) goto LAB_1000e3be;
    goto LAB_1000e49d;
  case 6:
    pbVar7 = pbVar7 + -1;
    this = pbVar7;
    param_3 = pbVar7;
    if (((char)bVar6 < '1') || ('9' < (char)bVar6)) {
      if (bVar6 == 0x2b) goto LAB_1000e3f3;
      if (bVar6 == 0x2d) goto LAB_1000e3e7;
      if (bVar6 != 0x30) goto LAB_1000e49d;
LAB_1000e38c:
      iVar9 = 8;
      iVar5 = local_14;
      goto LAB_1000e17c;
    }
    break;
  case 7:
    if (((char)bVar6 < '1') || ('9' < (char)bVar6)) {
      pbVar7 = param_3;
      if (bVar6 == 0x30) goto LAB_1000e38c;
      goto LAB_1000e49d;
    }
    break;
  case 8:
    local_24 = 1;
    while (bVar6 == 0x30) {
      bVar6 = *pbVar8;
      pbVar8 = pbVar8 + 1;
    }
    if (((char)bVar6 < '1') || ('9' < (char)bVar6)) goto LAB_1000e498;
    break;
  case 9:
    local_24 = 1;
    pbVar7 = (byte *)0x0;
    goto LAB_1000e41e;
  default:
    goto switchD_1000e188_caseD_a;
  case 0xb:
    if (param_7 != 0) {
      if (bVar6 == 0x2b) {
LAB_1000e3f3:
        iVar9 = 7;
        this = pbVar7;
        param_3 = pbVar7;
        iVar5 = local_14;
      }
      else {
        param_3 = pbVar7;
        if (bVar6 != 0x2d) goto LAB_1000e49d;
LAB_1000e3e7:
        local_1c = -1;
        iVar9 = 7;
        this = pbVar7;
        param_3 = pbVar7;
        iVar5 = local_14;
      }
      goto LAB_1000e17c;
    }
    iVar9 = 10;
    pbVar8 = pbVar7;
switchD_1000e188_caseD_a:
    pbVar7 = pbVar8;
    iVar5 = local_14;
    if (iVar9 != 10) goto LAB_1000e17c;
    goto LAB_1000e49d;
  }
  iVar9 = 9;
LAB_1000e3be:
  pbVar8 = pbVar8 + -1;
  iVar5 = local_14;
  goto LAB_1000e17c;
LAB_1000e41e:
  if (DAT_10020a98 < 2) {
    uVar3 = (byte)PTR_DAT_10020aa4[(uint)bVar6 * 2] & 4;
    this = PTR_DAT_10020aa4;
  }
  else {
    pbVar10 = (byte *)0x4;
    uVar3 = FUN_1000af1a(this,(uint)bVar6,4);
    this = pbVar10;
  }
  if (uVar3 == 0) goto LAB_1000e468;
  this = (void *)(int)(char)bVar6;
  pbVar7 = (byte *)((int)this + (int)pbVar7 * 10 + -0x30);
  if (0x1450 < (int)pbVar7) goto LAB_1000e460;
  bVar6 = *pbVar8;
  pbVar8 = pbVar8 + 1;
  goto LAB_1000e41e;
LAB_1000e460:
  pbVar7 = (byte *)0x1451;
LAB_1000e468:
  while( true ) {
    local_20 = pbVar7;
    if (DAT_10020a98 < 2) {
      uVar3 = (byte)PTR_DAT_10020aa4[(uint)bVar6 * 2] & 4;
      this = PTR_DAT_10020aa4;
    }
    else {
      pbVar7 = (byte *)0x4;
      uVar3 = FUN_1000af1a(this,(uint)bVar6,4);
      this = pbVar7;
    }
    if (uVar3 == 0) break;
    bVar6 = *pbVar8;
    pbVar8 = pbVar8 + 1;
    pbVar7 = local_20;
  }
LAB_1000e498:
  pbVar7 = pbVar8 + -1;
LAB_1000e49d:
  *param_2 = (int)pbVar7;
  if (local_14 == 0) {
    local_44 = 0;
    local_3a = 0;
    local_3e = (byte *)0x0;
    param_3 = (byte *)0x0;
    local_18 = 4;
    goto LAB_1000e5ab;
  }
  pcVar4 = local_10;
  if (0x18 < local_8) {
    if ('\x04' < local_49) {
      local_49 = local_49 + '\x01';
    }
    local_8 = 0x18;
    local_c = local_c + 1;
    pcVar4 = local_10 + -1;
  }
  if (local_8 == 0) {
    local_44 = 0;
    local_3a = 0;
    local_3e = (byte *)0x0;
    param_3 = (byte *)0x0;
  }
  else {
    while (pcVar4 = pcVar4 + -1, *pcVar4 == '\0') {
      local_8 = local_8 - 1;
      local_c = local_c + 1;
    }
    FUN_1000e05e(local_60,local_8,(uint *)&local_44);
    pbVar8 = local_20;
    if (local_1c < 0) {
      pbVar8 = (byte *)-(int)local_20;
    }
    pbVar8 = pbVar8 + local_c;
    if (local_24 == 0) {
      pbVar8 = pbVar8 + param_5;
    }
    if (local_28 == 0) {
      pbVar8 = pbVar8 + -param_6;
    }
    if ((int)pbVar8 < 0x1451) {
      if (-0x1451 < (int)pbVar8) {
        FUN_10010811((int *)&local_44,(uint)pbVar8,param_4);
        param_3 = (byte *)CONCAT22(uStack_40,uStack_42);
        goto LAB_1000e530;
      }
      local_34 = 1;
    }
    else {
      local_30 = 1;
    }
    local_3a = (ushort)param_3;
    local_3e = param_3;
    local_44 = local_3a;
  }
LAB_1000e530:
  if (local_30 == 0) {
    if (local_34 != 0) {
      local_44 = 0;
      local_3a = 0;
      local_3e = (byte *)0x0;
      param_3 = (byte *)0x0;
      local_18 = 1;
    }
  }
  else {
    param_3 = (byte *)0x0;
    local_3a = 0x7fff;
    local_3e = (byte *)0x80000000;
    local_44 = 0;
    local_18 = 2;
  }
LAB_1000e5ab:
  *(byte **)(param_1 + 3) = local_3e;
  *(byte **)(param_1 + 1) = param_3;
  param_1[5] = local_3a | (ushort)local_2c;
  *param_1 = local_44;
  return local_18;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e5f6 FUN_1000e5f6
 * Signature and identifiers may be inferred. Body: 1000e5f6-1000e631
 * Decompiler message: 
 */

uint __thiscall FUN_1000e5f6(void *this,undefined4 *param_1,int *param_2,byte *param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  ushort local_10 [6];
  
  uVar1 = FUN_1000e125(this,local_10,param_2,param_3,param_4,0,0,0);
  iVar2 = FUN_1000b463(local_10,param_1);
  if (iVar2 == 1) {
    uVar1 = uVar1 | 2;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e632 FUN_1000e632
 * Signature and identifiers may be inferred. Body: 1000e632-1000e8c4
 * Decompiler message: 
 */

undefined4 __cdecl
FUN_1000e632(uint param_1,uint param_2,uint param_3,int param_4,byte param_5,short *param_6)

{
  short *psVar1;
  uint uVar2;
  short *psVar3;
  char cVar4;
  uint uVar5;
  short *psVar6;
  short *psVar7;
  short sVar8;
  int iVar9;
  int iVar10;
  char *pcVar11;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_1a;
  undefined1 local_19;
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  undefined2 local_14;
  undefined4 local_12;
  undefined4 local_e;
  undefined1 local_a;
  char cStack_9;
  undefined4 local_8;
  
  psVar3 = param_6;
  uVar5 = param_3 & 0x7fff;
  local_20 = 0xcc;
  local_1f = 0xcc;
  local_1e = 0xcc;
  local_1d = 0xcc;
  local_1c = 0xcc;
  local_1b = 0xcc;
  local_1a = 0xcc;
  local_19 = 0xcc;
  local_18 = 0xcc;
  local_17 = 0xcc;
  local_16 = 0xfb;
  local_15 = 0x3f;
  local_8 = 1;
  if ((param_3 & 0x8000) == 0) {
    *(undefined1 *)(param_6 + 1) = 0x20;
  }
  else {
    *(undefined1 *)(param_6 + 1) = 0x2d;
  }
  if ((((short)uVar5 != 0) || (param_2 != 0)) || (param_1 != 0)) {
    if ((short)uVar5 == 0x7fff) {
      *param_6 = 1;
      if (((param_2 == 0x80000000) && (param_1 == 0)) || ((param_2 & 0x40000000) != 0)) {
        if (((param_3 & 0x8000) == 0) || (param_2 != 0xc0000000)) {
          if ((param_2 != 0x80000000) || (param_1 != 0)) goto LAB_1000e727;
          pcVar11 = "1#INF";
        }
        else {
          if (param_1 != 0) {
LAB_1000e727:
            pcVar11 = "1#QNAN";
            goto LAB_1000e72c;
          }
          pcVar11 = "1#IND";
        }
        FUN_1000b6f0((uint *)(param_6 + 2),(uint *)pcVar11);
        *(undefined1 *)((int)psVar3 + 3) = 5;
      }
      else {
        pcVar11 = "1#SNAN";
LAB_1000e72c:
        FUN_1000b6f0((uint *)(param_6 + 2),(uint *)pcVar11);
        *(undefined1 *)((int)psVar3 + 3) = 6;
      }
      return 0;
    }
    local_14 = 0;
    local_a = (undefined1)uVar5;
    cStack_9 = (char)(uVar5 >> 8);
    sVar8 = (short)(((uVar5 >> 8) + (param_2 >> 0x18) * 2) * 0x4d + -0x134312f4 + uVar5 * 0x4d10 >>
                   0x10);
    local_e = param_2;
    local_12 = param_1;
    FUN_10010811((int *)&local_14,-(int)sVar8,1);
    if (0x3ffe < CONCAT11(cStack_9,local_a)) {
      sVar8 = sVar8 + 1;
      FUN_100105f1((int *)&local_14,(int *)&local_20);
    }
    *psVar3 = sVar8;
    iVar10 = param_4;
    if (((param_5 & 1) == 0) || (iVar10 = param_4 + sVar8, 0 < param_4 + sVar8)) {
      if (0x15 < iVar10) {
        iVar10 = 0x15;
      }
      iVar9 = CONCAT11(cStack_9,local_a) - 0x3ffe;
      local_a = 0;
      cStack_9 = '\0';
      param_6 = (short *)&DAT_00000008;
      do {
        FUN_1000e003((uint *)&local_14);
        param_6 = (short *)((int)param_6 + -1);
      } while (param_6 != (short *)0x0);
      if (iVar9 < 0) {
        param_6 = (short *)0x0;
        for (uVar5 = -iVar9 & 0xff; uVar5 != 0; uVar5 = uVar5 - 1) {
          FUN_1000e031((uint *)&local_14);
        }
      }
      param_4 = iVar10 + 1;
      psVar6 = psVar3 + 2;
      param_6 = psVar6;
      uVar5 = local_12;
      uVar2 = local_e;
      if (0 < param_4) {
        do {
          local_e._2_2_ = (undefined2)(uVar2 >> 0x10);
          local_e._0_2_ = (undefined2)uVar2;
          local_12._2_2_ = (undefined2)(uVar5 >> 0x10);
          local_12._0_2_ = (undefined2)uVar5;
          param_1 = CONCAT22((undefined2)local_12,local_14);
          param_2 = CONCAT22((undefined2)local_e,local_12._2_2_);
          param_3 = CONCAT13(cStack_9,CONCAT12(local_a,local_e._2_2_));
          local_12 = uVar5;
          local_e = uVar2;
          FUN_1000e003((uint *)&local_14);
          FUN_1000e003((uint *)&local_14);
          ___add_12((uint *)&local_14,&param_1);
          FUN_1000e003((uint *)&local_14);
          cVar4 = cStack_9;
          cStack_9 = '\0';
          psVar6 = (short *)((int)param_6 + 1);
          param_4 = param_4 + -1;
          *(char *)param_6 = cVar4 + '0';
          param_6 = psVar6;
          uVar5 = local_12;
          uVar2 = local_e;
        } while (param_4 != 0);
      }
      psVar7 = psVar6 + -1;
      psVar1 = psVar3 + 2;
      if ('4' < *(char *)((int)psVar6 + -1)) {
        for (; psVar1 <= psVar7; psVar7 = (short *)((int)psVar7 + -1)) {
          if ((char)*psVar7 != '9') {
            if (psVar1 <= psVar7) goto LAB_1000e884;
            break;
          }
          *(char *)psVar7 = '0';
        }
        psVar7 = (short *)((int)psVar7 + 1);
        *psVar3 = *psVar3 + 1;
LAB_1000e884:
        *(char *)psVar7 = (char)*psVar7 + '\x01';
LAB_1000e886:
        cVar4 = ((char)psVar7 - (char)psVar3) + -3;
        *(char *)((int)psVar3 + 3) = cVar4;
        *(undefined1 *)(cVar4 + 4 + (int)psVar3) = 0;
        return local_8;
      }
      for (; psVar1 <= psVar7; psVar7 = (short *)((int)psVar7 + -1)) {
        if ((char)*psVar7 != '0') {
          if (psVar1 <= psVar7) goto LAB_1000e886;
          break;
        }
      }
      *psVar3 = 0;
      *(undefined1 *)(psVar3 + 1) = 0x20;
      *(undefined1 *)((int)psVar3 + 3) = 1;
      *(char *)psVar1 = '0';
      goto LAB_1000e8bc;
    }
  }
  *psVar3 = 0;
  *(undefined1 *)(psVar3 + 1) = 0x20;
  *(undefined1 *)((int)psVar3 + 3) = 1;
  *(undefined1 *)(psVar3 + 2) = 0x30;
LAB_1000e8bc:
  *(undefined1 *)((int)psVar3 + 5) = 0;
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e8c5 FUN_1000e8c5
 * Signature and identifiers may be inferred. Body: 1000e8c5-1000e937
 * Decompiler message: 
 */

void __cdecl FUN_1000e8c5(uint param_1)

{
  DWORD *pDVar1;
  uint *puVar2;
  int iVar3;
  
  pDVar1 = FUN_1000e941();
  iVar3 = 0;
  *pDVar1 = param_1;
  puVar2 = &DAT_10021238;
  do {
    if (param_1 == *puVar2) {
      pDVar1 = FUN_1000e938();
      *pDVar1 = *(DWORD *)(iVar3 * 8 + 0x1002123c);
      return;
    }
    puVar2 = puVar2 + 2;
    iVar3 = iVar3 + 1;
  } while (puVar2 < &DAT_100213a0);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    pDVar1 = FUN_1000e938();
    *pDVar1 = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    pDVar1 = FUN_1000e938();
    *pDVar1 = 8;
    return;
  }
  pDVar1 = FUN_1000e938();
  *pDVar1 = 0x16;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e938 FUN_1000e938
 * Signature and identifiers may be inferred. Body: 1000e938-1000e940
 * Decompiler message: 
 */

DWORD * FUN_1000e938(void)

{
  DWORD *pDVar1;
  
  pDVar1 = FUN_1000a40f();
  return pDVar1 + 2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e941 FUN_1000e941
 * Signature and identifiers may be inferred. Body: 1000e941-1000e949
 * Decompiler message: 
 */

DWORD * FUN_1000e941(void)

{
  DWORD *pDVar1;
  
  pDVar1 = FUN_1000a40f();
  return pDVar1 + 3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e94a FUN_1000e94a
 * Signature and identifiers may be inferred. Body: 1000e94a-1000ea6c
 * Decompiler message: 
 */

uint FUN_1000e94a(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int *piVar3;
  uint uVar4;
  int local_8;
  int local_4;
  
  uVar4 = 0xffffffff;
  FUN_10009fed(0x12);
  local_8 = 0;
  local_4 = 0;
  piVar3 = &DAT_100e0500;
  while (puVar2 = (undefined4 *)*piVar3, puVar1 = puVar2, puVar2 != (undefined4 *)0x0) {
    for (; puVar2 < puVar1 + 0x120; puVar2 = puVar2 + 9) {
      if ((*(byte *)(puVar2 + 1) & 1) == 0) {
        if (puVar2[2] == 0) {
          FUN_10009fed(0x11);
          if (puVar2[2] == 0) {
            InitializeCriticalSection((LPCRITICAL_SECTION)(puVar2 + 3));
            puVar2[2] = puVar2[2] + 1;
          }
          FUN_1000a04e(0x11);
        }
        EnterCriticalSection((LPCRITICAL_SECTION)(puVar2 + 3));
        if ((*(byte *)(puVar2 + 1) & 1) == 0) {
          *puVar2 = 0xffffffff;
          uVar4 = ((int)puVar2 - *piVar3) / 0x24 + local_4;
          if (uVar4 != 0xffffffff) goto LAB_1000ea5c;
          break;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)(puVar2 + 3));
      }
      puVar1 = (undefined4 *)*piVar3;
    }
    local_4 = local_4 + 0x20;
    piVar3 = piVar3 + 1;
    local_8 = local_8 + 1;
    if (0x100e05ff < (int)piVar3) goto LAB_1000ea5c;
  }
  puVar2 = _malloc(0x480);
  if (puVar2 != (undefined4 *)0x0) {
    DAT_100e063c = DAT_100e063c + 0x20;
    (&DAT_100e0500)[local_8] = puVar2;
    puVar1 = puVar2;
    for (; puVar2 < puVar1 + 0x120; puVar2 = puVar2 + 9) {
      *(undefined1 *)(puVar2 + 1) = 0;
      *puVar2 = 0xffffffff;
      puVar2[2] = 0;
      *(undefined1 *)((int)puVar2 + 5) = 10;
      puVar1 = (undefined4 *)(&DAT_100e0500)[local_8];
    }
    uVar4 = local_8 << 5;
    FUN_1000ec51(uVar4);
  }
LAB_1000ea5c:
  FUN_1000a04e(0x12);
  return uVar4;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ea6d FUN_1000ea6d
 * Signature and identifiers may be inferred. Body: 1000ea6d-1000eae8
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000ea6d(uint param_1,HANDLE param_2)

{
  DWORD *pDVar1;
  int iVar2;
  DWORD nStdHandle;
  
  if (param_1 < DAT_100e063c) {
    iVar2 = (param_1 & 0x1f) * 0x24;
    if (*(int *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar2) == -1) {
      if (DAT_100deb5c == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_1000eac6;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,param_2);
      }
LAB_1000eac6:
      *(HANDLE *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar2) = param_2;
      return 0;
    }
  }
  pDVar1 = FUN_1000e938();
  *pDVar1 = 9;
  pDVar1 = FUN_1000e941();
  *pDVar1 = 0;
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eae9 FUN_1000eae9
 * Signature and identifiers may be inferred. Body: 1000eae9-1000eb67
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000eae9(uint param_1)

{
  int *piVar1;
  DWORD *pDVar2;
  int iVar3;
  DWORD nStdHandle;
  
  if (param_1 < DAT_100e063c) {
    iVar3 = (param_1 & 0x1f) * 0x24;
    piVar1 = (int *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar3);
    if (((*(byte *)(piVar1 + 1) & 1) != 0) && (*piVar1 != -1)) {
      if (DAT_100deb5c == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_1000eb45;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,(HANDLE)0x0);
      }
LAB_1000eb45:
      *(undefined4 *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar3) = 0xffffffff;
      return 0;
    }
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eb68 FUN_1000eb68
 * Signature and identifiers may be inferred. Body: 1000eb68-1000eba9
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000eb68(uint param_1)

{
  DWORD *pDVar1;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    return *(undefined4 *)((&DAT_100e0500)[(int)param_1 >> 5] + (param_1 & 0x1f) * 0x24);
  }
  pDVar1 = FUN_1000e938();
  *pDVar1 = 9;
  pDVar1 = FUN_1000e941();
  *pDVar1 = 0;
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ebaa FUN_1000ebaa
 * Signature and identifiers may be inferred. Body: 1000ebaa-1000ec50
 * Decompiler message: 
 */

uint __cdecl FUN_1000ebaa(HANDLE param_1,uint param_2)

{
  DWORD DVar1;
  uint uVar2;
  DWORD *pDVar3;
  byte bVar4;
  
  bVar4 = 0;
  if ((param_2 & 8) != 0) {
    bVar4 = 0x20;
  }
  if ((param_2 & 0x4000) != 0) {
    bVar4 = bVar4 | 0x80;
  }
  if ((param_2 & 0x80) != 0) {
    bVar4 = bVar4 | 0x10;
  }
  DVar1 = GetFileType(param_1);
  if (DVar1 == 0) {
    DVar1 = GetLastError();
    FUN_1000e8c5(DVar1);
  }
  else {
    if (DVar1 == 2) {
      bVar4 = bVar4 | 0x40;
    }
    else if (DVar1 == 3) {
      bVar4 = bVar4 | 8;
    }
    uVar2 = FUN_1000e94a();
    if (uVar2 != 0xffffffff) {
      FUN_1000ea6d(uVar2,param_1);
      *(byte *)((&DAT_100e0500)[(int)uVar2 >> 5] + 4 + (uVar2 & 0x1f) * 0x24) = bVar4 | 1;
      FUN_1000ecb0(uVar2);
      return uVar2;
    }
    pDVar3 = FUN_1000e938();
    *pDVar3 = 0x18;
    pDVar3 = FUN_1000e941();
    *pDVar3 = 0;
  }
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ec51 FUN_1000ec51
 * Signature and identifiers may be inferred. Body: 1000ec51-1000ecaf
 * Decompiler message: 
 */

void __cdecl FUN_1000ec51(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (param_1 & 0x1f) * 0x24;
  iVar1 = (&DAT_100e0500)[(int)param_1 >> 5] + iVar2;
  if (*(int *)(iVar1 + 8) == 0) {
    FUN_10009fed(0x11);
    if (*(int *)(iVar1 + 8) == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(iVar1 + 0xc));
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
    }
    FUN_1000a04e(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_100e0500)[(int)param_1 >> 5] + 0xc + iVar2));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ecb0 FUN_1000ecb0
 * Signature and identifiers may be inferred. Body: 1000ecb0-1000ecd1
 * Decompiler message: 
 */

void __cdecl FUN_1000ecb0(uint param_1)

{
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             ((&DAT_100e0500)[(int)param_1 >> 5] + 0xc + (param_1 & 0x1f) * 0x24));
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ecd2 gap_routine_1000ecd2
 * Signature and identifiers may be inferred. Body: 1000ecd2-1000ed52
 * Decompiler message: 
 */

int gap_routine_1000ecd2(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  FUN_10009fed(2);
  iVar5 = 3;
  if (3 < DAT_100e04e0) {
    do {
      iVar4 = iVar5 * 4;
      piVar1 = *(int **)(iVar4 + DAT_100df188);
      if (piVar1 != (int *)0x0) {
        if (((*(byte *)(piVar1 + 3) & 0x83) != 0) && (iVar2 = FUN_1001088d(piVar1), iVar2 != -1)) {
          iVar3 = iVar3 + 1;
        }
        if (0x13 < iVar5) {
          DeleteCriticalSection((LPCRITICAL_SECTION)(*(int *)(iVar4 + DAT_100df188) + 0x20));
          FUN_100073e0(*(undefined **)(iVar4 + DAT_100df188));
          *(undefined4 *)(iVar4 + DAT_100df188) = 0;
        }
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_100e04e0);
  }
  FUN_1000a04e(2);
  return iVar3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ed53 gap_routine_1000ed53
 * Signature and identifiers may be inferred. Body: 1000ed53-1000ed64
 * Decompiler message: 
 */

int gap_routine_1000ed53(int *param_1)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    iVar1 = FUN_1000ee15(0);
    return iVar1;
  }
  FUN_1000bff5((uint)param_1);
  iVar1 = FUN_1000ed82(param_1);
  FUN_1000c047((uint)param_1);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ed65 gap_routine_1000ed65
 * Signature and identifiers may be inferred. Body: 1000ed65-1000ed81
 * Decompiler message: 
 */

int gap_routine_1000ed65(void)

{
  int iVar1;
  int *unaff_ESI;
  
  FUN_1000bff5((uint)unaff_ESI);
  iVar1 = FUN_1000ed82(unaff_ESI);
  FUN_1000c047((uint)unaff_ESI);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ed82 FUN_1000ed82
 * Signature and identifiers may be inferred. Body: 1000ed82-1000edaf
 * Decompiler message: 
 */

int __cdecl FUN_1000ed82(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_1000edb0(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((*(byte *)((int)param_1 + 0xd) & 0x40) != 0) {
    iVar1 = FUN_1001090a(param_1[4]);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000edb0 FUN_1000edb0
 * Signature and identifiers may be inferred. Body: 1000edb0-1000ee0b
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000edb0(int *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if ((((byte)param_1[3] & 3) == 2) && ((param_1[3] & 0x108U) != 0)) {
    uVar3 = *param_1 - param_1[2];
    if (0 < (int)uVar3) {
      uVar1 = FUN_1000bcdc(param_1[4],(char *)param_1[2],uVar3);
      if (uVar1 == uVar3) {
        if ((param_1[3] & 0x80U) != 0) {
          param_1[3] = param_1[3] & 0xfffffffd;
        }
      }
      else {
        param_1[3] = param_1[3] | 0x20;
        uVar2 = 0xffffffff;
      }
    }
  }
  param_1[1] = 0;
  *param_1 = param_1[2];
  return uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ee0c gap_routine_1000ee0c
 * Signature and identifiers may be inferred. Body: 1000ee0c-1000ee14
 * Decompiler message: 
 */

void gap_routine_1000ee0c(void)

{
  FUN_1000ee15(1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ee15 FUN_1000ee15
 * Signature and identifiers may be inferred. Body: 1000ee15-1000eeb8
 * Decompiler message: 
 */

int __cdecl FUN_1000ee15(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  FUN_10009fed(2);
  iVar4 = 0;
  if (0 < DAT_100e04e0) {
    do {
      iVar2 = *(int *)(DAT_100df188 + iVar4 * 4);
      if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0xc) & 0x83) != 0)) {
        FUN_1000c024(iVar4,iVar2);
        piVar1 = *(int **)(DAT_100df188 + iVar4 * 4);
        if ((piVar1[3] & 0x83U) != 0) {
          if (param_1 == 1) {
            iVar2 = FUN_1000ed82(piVar1);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          else if ((param_1 == 0) && ((piVar1[3] & 2U) != 0)) {
            iVar2 = FUN_1000ed82(piVar1);
            if (iVar2 == -1) {
              iVar5 = -1;
            }
          }
        }
        FUN_1000c076(iVar4,*(int *)(DAT_100df188 + iVar4 * 4));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_100e04e0);
  }
  FUN_1000a04e(2);
  if (param_1 != 1) {
    iVar3 = iVar5;
  }
  return iVar3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eeb9 gap_routine_1000eeb9
 * Signature and identifiers may be inferred. Body: 1000eeb9-1000eec0
 * Decompiler message: 
 */

int gap_routine_1000eeb9(int param_1)

{
  return param_1 + -0x20;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eec1 FUN_1000eec1
 * Signature and identifiers may be inferred. Body: 1000eec1-1000ef2f
 * Decompiler message: 
 */

uint __cdecl FUN_1000eec1(uint param_1)

{
  void *extraout_ECX;
  bool bVar1;
  void *this;
  
  if (DAT_100ded60 == 0) {
    if ((0x60 < (int)param_1) && ((int)param_1 < 0x7b)) {
      return param_1 - 0x20;
    }
  }
  else {
    InterlockedIncrement(&DAT_100deef0);
    bVar1 = DAT_100deee0 != 0;
    this = extraout_ECX;
    if (bVar1) {
      InterlockedDecrement(&DAT_100deef0);
      this = (void *)0x13;
      FUN_10009fed(0x13);
    }
    param_1 = FUN_1000ef30(this,param_1);
    if (bVar1) {
      FUN_1000a04e(0x13);
    }
    else {
      InterlockedDecrement(&DAT_100deef0);
    }
  }
  return param_1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ef30 FUN_1000ef30
 * Signature and identifiers may be inferred. Body: 1000ef30-1000effb
 * Decompiler message: 
 */

uint __thiscall FUN_1000ef30(void *this,uint param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  void *local_8;
  
  uVar1 = param_1;
  if (DAT_100ded60 == 0) {
    if ((0x60 < (int)param_1) && ((int)param_1 < 0x7b)) {
      uVar1 = param_1 - 0x20;
    }
  }
  else {
    local_8 = this;
    if ((int)param_1 < 0x100) {
      if (DAT_10020a98 < 2) {
        uVar2 = (byte)PTR_DAT_10020aa4[param_1 * 2] & 2;
      }
      else {
        uVar2 = FUN_1000af1a(this,param_1,2);
      }
      if (uVar2 == 0) {
        return uVar1;
      }
    }
    if ((PTR_DAT_10020aa4[((int)uVar1 >> 8 & 0xffU) * 2 + 1] & 0x80) == 0) {
      param_1 = CONCAT31((int3)(param_1 >> 8),(char)uVar1) & 0xffff00ff;
      iVar3 = 1;
    }
    else {
      uVar2 = param_1 >> 0x10;
      param_1._0_2_ = CONCAT11((char)uVar1,(char)(uVar1 >> 8));
      param_1 = CONCAT22((short)uVar2,(undefined2)param_1) & 0xff00ffff;
      iVar3 = 2;
    }
    iVar3 = FUN_1000dd35(DAT_100ded60,0x200,(char *)&param_1,iVar3,(LPWSTR)&local_8,3,0,1);
    if (iVar3 != 0) {
      if (iVar3 == 1) {
        uVar1 = (uint)local_8 & 0xff;
      }
      else {
        uVar1 = (uint)local_8 & 0xffff;
      }
    }
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f01f gap_routine_1000f01f
 * Signature and identifiers may be inferred. Body: 1000f01a-1000f05f;1000f089-1000f08c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 gap_routine_1000f01f(void)

{
  uint uVar1;
  char *unaff_ESI;
  
  uVar1 = FUN_1000f08d(unaff_ESI);
  if (uVar1 != 0) {
    FUN_1000f3db((undefined4 *)unaff_ESI);
    FUN_100073e0(unaff_ESI);
    return 1;
  }
  PTR_PTR_10021b18 = unaff_ESI;
  FUN_1000f3db((undefined4 *)_DAT_100ded7c);
  FUN_100073e0(_DAT_100ded7c);
  _DAT_100ded7c = unaff_ESI;
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f08d FUN_1000f08d
 * Signature and identifiers may be inferred. Body: 1000f08d-1000f3da
 * Decompiler message: 
 */

uint __cdecl FUN_1000f08d(char *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  uint uVar36;
  uint uVar37;
  uint uVar38;
  uint uVar39;
  uint uVar40;
  uint uVar41;
  uint uVar42;
  uint uVar43;
  
  uVar1 = (uint)DAT_100dedb6;
  uVar43 = (uint)DAT_100dedb8;
  if (param_1 == (char *)0x0) {
    uVar43 = 0xffffffff;
  }
  else {
    uVar2 = FUN_100115a5(1,uVar1,0x31,param_1 + 4);
    uVar3 = FUN_100115a5(1,uVar1,0x32,param_1 + 8);
    uVar4 = FUN_100115a5(1,uVar1,0x33,param_1 + 0xc);
    uVar5 = FUN_100115a5(1,uVar1,0x34,param_1 + 0x10);
    uVar6 = FUN_100115a5(1,uVar1,0x35,param_1 + 0x14);
    uVar7 = FUN_100115a5(1,uVar1,0x36,param_1 + 0x18);
    uVar8 = FUN_100115a5(1,uVar1,0x37,param_1);
    uVar9 = FUN_100115a5(1,uVar1,0x2a,param_1 + 0x20);
    uVar10 = FUN_100115a5(1,uVar1,0x2b,param_1 + 0x24);
    uVar11 = FUN_100115a5(1,uVar1,0x2c,param_1 + 0x28);
    uVar12 = FUN_100115a5(1,uVar1,0x2d,param_1 + 0x2c);
    uVar13 = FUN_100115a5(1,uVar1,0x2e,param_1 + 0x30);
    uVar14 = FUN_100115a5(1,uVar1,0x2f,param_1 + 0x34);
    uVar15 = FUN_100115a5(1,uVar1,0x30,param_1 + 0x1c);
    uVar16 = FUN_100115a5(1,uVar1,0x44,param_1 + 0x38);
    uVar17 = FUN_100115a5(1,uVar1,0x45,param_1 + 0x3c);
    uVar18 = FUN_100115a5(1,uVar1,0x46,param_1 + 0x40);
    uVar19 = FUN_100115a5(1,uVar1,0x47,param_1 + 0x44);
    uVar20 = FUN_100115a5(1,uVar1,0x48,param_1 + 0x48);
    uVar21 = FUN_100115a5(1,uVar1,0x49,param_1 + 0x4c);
    uVar22 = FUN_100115a5(1,uVar1,0x4a,param_1 + 0x50);
    uVar23 = FUN_100115a5(1,uVar1,0x4b,param_1 + 0x54);
    uVar24 = FUN_100115a5(1,uVar1,0x4c,param_1 + 0x58);
    uVar25 = FUN_100115a5(1,uVar1,0x4d,param_1 + 0x5c);
    uVar26 = FUN_100115a5(1,uVar1,0x4e,param_1 + 0x60);
    uVar27 = FUN_100115a5(1,uVar1,0x4f,param_1 + 100);
    uVar28 = FUN_100115a5(1,uVar1,0x38,param_1 + 0x68);
    uVar29 = FUN_100115a5(1,uVar1,0x39,param_1 + 0x6c);
    uVar30 = FUN_100115a5(1,uVar1,0x3a,param_1 + 0x70);
    uVar31 = FUN_100115a5(1,uVar1,0x3b,param_1 + 0x74);
    uVar32 = FUN_100115a5(1,uVar1,0x3c,param_1 + 0x78);
    uVar33 = FUN_100115a5(1,uVar1,0x3d,param_1 + 0x7c);
    uVar34 = FUN_100115a5(1,uVar1,0x3e,param_1 + 0x80);
    uVar35 = FUN_100115a5(1,uVar1,0x3f,param_1 + 0x84);
    uVar36 = FUN_100115a5(1,uVar1,0x40,param_1 + 0x88);
    uVar37 = FUN_100115a5(1,uVar1,0x41,param_1 + 0x8c);
    uVar38 = FUN_100115a5(1,uVar1,0x42,param_1 + 0x90);
    uVar39 = FUN_100115a5(1,uVar1,0x43,param_1 + 0x94);
    uVar40 = FUN_100115a5(1,uVar1,0x28,param_1 + 0x98);
    uVar1 = FUN_100115a5(1,uVar1,0x29,param_1 + 0x9c);
    uVar41 = FUN_100115a5(1,uVar43,0x1f,param_1 + 0xa0);
    uVar42 = FUN_100115a5(1,uVar43,0x20,param_1 + 0xa4);
    uVar43 = FUN_100115a5(1,uVar43,0x1003,param_1 + 0xa8);
    uVar43 = uVar43 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7 | uVar8 | uVar9 | uVar10 |
                      uVar11 | uVar12 | uVar13 | uVar14 | uVar15 | uVar16 | uVar17 | uVar18 | uVar19
                      | uVar20 | uVar21 | uVar22 | uVar23 | uVar24 | uVar25 | uVar26 | uVar27 |
                      uVar28 | uVar29 | uVar30 | uVar31 | uVar32 | uVar33 | uVar34 | uVar35 | uVar36
                      | uVar37 | uVar38 | uVar39 | uVar40 | uVar1 | uVar41 | uVar42;
  }
  return uVar43;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f3db FUN_1000f3db
 * Signature and identifiers may be inferred. Body: 1000f3db-1000f56a
 * Decompiler message: 
 */

void __cdecl FUN_1000f3db(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    FUN_100073e0((undefined *)param_1[1]);
    FUN_100073e0((undefined *)param_1[2]);
    FUN_100073e0((undefined *)param_1[3]);
    FUN_100073e0((undefined *)param_1[4]);
    FUN_100073e0((undefined *)param_1[5]);
    FUN_100073e0((undefined *)param_1[6]);
    FUN_100073e0((undefined *)*param_1);
    FUN_100073e0((undefined *)param_1[8]);
    FUN_100073e0((undefined *)param_1[9]);
    FUN_100073e0((undefined *)param_1[10]);
    FUN_100073e0((undefined *)param_1[0xb]);
    FUN_100073e0((undefined *)param_1[0xc]);
    FUN_100073e0((undefined *)param_1[0xd]);
    FUN_100073e0((undefined *)param_1[7]);
    FUN_100073e0((undefined *)param_1[0xe]);
    FUN_100073e0((undefined *)param_1[0xf]);
    FUN_100073e0((undefined *)param_1[0x10]);
    FUN_100073e0((undefined *)param_1[0x11]);
    FUN_100073e0((undefined *)param_1[0x12]);
    FUN_100073e0((undefined *)param_1[0x13]);
    FUN_100073e0((undefined *)param_1[0x14]);
    FUN_100073e0((undefined *)param_1[0x15]);
    FUN_100073e0((undefined *)param_1[0x16]);
    FUN_100073e0((undefined *)param_1[0x17]);
    FUN_100073e0((undefined *)param_1[0x18]);
    FUN_100073e0((undefined *)param_1[0x19]);
    FUN_100073e0((undefined *)param_1[0x1a]);
    FUN_100073e0((undefined *)param_1[0x1b]);
    FUN_100073e0((undefined *)param_1[0x1c]);
    FUN_100073e0((undefined *)param_1[0x1d]);
    FUN_100073e0((undefined *)param_1[0x1e]);
    FUN_100073e0((undefined *)param_1[0x1f]);
    FUN_100073e0((undefined *)param_1[0x20]);
    FUN_100073e0((undefined *)param_1[0x21]);
    FUN_100073e0((undefined *)param_1[0x22]);
    FUN_100073e0((undefined *)param_1[0x23]);
    FUN_100073e0((undefined *)param_1[0x24]);
    FUN_100073e0((undefined *)param_1[0x25]);
    FUN_100073e0((undefined *)param_1[0x26]);
    FUN_100073e0((undefined *)param_1[0x27]);
    FUN_100073e0((undefined *)param_1[0x28]);
    FUN_100073e0((undefined *)param_1[0x29]);
    FUN_100073e0((undefined *)param_1[0x2a]);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f56b locale_callback_entry_1000f56b
 * Signature and identifiers may be inferred. Body: 1000f56b-1000f73f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 locale_callback_entry_1000f56b(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  
  uVar5 = (uint)DAT_100dedb2;
  if (DAT_100ded68 == 0) {
    FUN_100073e0(DAT_100ded80);
    FUN_100073e0(DAT_100ded84);
    FUN_100073e0(DAT_100ded88);
    DAT_100ded80 = (undefined *)0x0;
    DAT_100ded84 = (undefined *)0x0;
    DAT_100ded88 = (char *)0x0;
    pvVar4 = _malloc(2);
    *(void **)PTR_PTR_10021c08 = pvVar4;
    if (*(uint **)PTR_PTR_10021c08 != (uint *)0x0) {
      FUN_1000b6f0(*(uint **)PTR_PTR_10021c08,(uint *)&DAT_10019dcc);
      pvVar4 = _malloc(2);
      *(void **)(PTR_PTR_10021c08 + 4) = pvVar4;
      if (*(undefined1 **)(PTR_PTR_10021c08 + 4) != (undefined1 *)0x0) {
        **(undefined1 **)(PTR_PTR_10021c08 + 4) = 0;
        pvVar4 = _malloc(2);
        *(void **)(PTR_PTR_10021c08 + 8) = pvVar4;
        if (*(undefined1 **)(PTR_PTR_10021c08 + 8) != (undefined1 *)0x0) {
          **(undefined1 **)(PTR_PTR_10021c08 + 8) = 0;
          DAT_10020a9c = **(undefined1 **)PTR_PTR_10021c08;
          _DAT_10020aa0 = 1;
          return 0;
        }
      }
    }
  }
  else {
    iVar1 = FUN_100115a5(1,uVar5,0xe,(char *)&DAT_100ded80);
    iVar2 = FUN_100115a5(1,uVar5,0xf,(char *)&DAT_100ded84);
    iVar3 = FUN_100115a5(1,uVar5,0x10,(char *)&DAT_100ded88);
    FUN_1000f740(DAT_100ded88);
    if ((iVar1 == 0 && iVar2 == 0) && iVar3 == 0) {
      if (*(undefined **)PTR_PTR_10021c08 != &DAT_10021bd0) {
        FUN_100073e0(*(undefined **)PTR_PTR_10021c08);
        FUN_100073e0(*(undefined **)(PTR_PTR_10021c08 + 4));
        FUN_100073e0(*(undefined **)(PTR_PTR_10021c08 + 8));
      }
      *(undefined **)PTR_PTR_10021c08 = DAT_100ded80;
      *(undefined **)(PTR_PTR_10021c08 + 4) = DAT_100ded84;
      *(char **)(PTR_PTR_10021c08 + 8) = DAT_100ded88;
      DAT_10020a9c = **(undefined1 **)PTR_PTR_10021c08;
      _DAT_10020aa0 = 1;
      return 0;
    }
    FUN_100073e0(DAT_100ded80);
    FUN_100073e0(DAT_100ded84);
    FUN_100073e0(DAT_100ded88);
    DAT_100ded80 = (undefined *)0x0;
    DAT_100ded84 = (undefined *)0x0;
    DAT_100ded88 = (char *)0x0;
  }
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f740 FUN_1000f740
 * Signature and identifiers may be inferred. Body: 1000f740-1000f776
 * Decompiler message: 
 */

void __cdecl FUN_1000f740(char *param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  
  cVar2 = *param_1;
  do {
    if (cVar2 == '\0') {
      return;
    }
    if ((cVar2 < '0') || ('9' < cVar2)) {
      pcVar3 = param_1;
      if (cVar2 != ';') goto LAB_1000f757;
      do {
        pcVar1 = pcVar3 + 1;
        *pcVar3 = pcVar3[1];
        pcVar3 = pcVar1;
      } while (*pcVar1 != '\0');
    }
    else {
      *param_1 = cVar2 + -0x30;
LAB_1000f757:
      param_1 = param_1 + 1;
    }
    cVar2 = *param_1;
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f777 locale_callback_entry_1000f777
 * Signature and identifiers may be inferred. Body: 1000f777-1000f841
 * Decompiler message: 
 */

undefined4 locale_callback_entry_1000f777(void)

{
  int *piVar1;
  uint uVar2;
  
  if (DAT_100ded64 == 0) {
    PTR_DAT_10021bd8 = *(undefined **)PTR_PTR_10021c08;
    PTR_DAT_10021bdc = *(undefined **)(PTR_PTR_10021c08 + 4);
    PTR_DAT_10021be0 = *(undefined **)(PTR_PTR_10021c08 + 8);
    PTR_PTR_10021c08 = (undefined *)&PTR_DAT_10021bd8;
    FUN_1000f99b((int)DAT_100ded8c);
    FUN_100073e0((undefined *)DAT_100ded8c);
    DAT_100ded8c = (int *)0x0;
    return 0;
  }
  piVar1 = FUN_1000c63f(1,0x30);
  if (piVar1 != (int *)0x0) {
    uVar2 = FUN_1000f842((int)piVar1);
    if (uVar2 == 0) {
      *piVar1 = *(int *)PTR_PTR_10021c08;
      piVar1[1] = *(int *)(PTR_PTR_10021c08 + 4);
      piVar1[2] = *(int *)(PTR_PTR_10021c08 + 8);
      PTR_PTR_10021c08 = (undefined *)piVar1;
      FUN_1000f99b((int)DAT_100ded8c);
      FUN_100073e0((undefined *)DAT_100ded8c);
      DAT_100ded8c = piVar1;
      return 0;
    }
    FUN_1000f99b((int)piVar1);
    FUN_100073e0((undefined *)piVar1);
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f842 FUN_1000f842
 * Signature and identifiers may be inferred. Body: 1000f842-1000f963
 * Decompiler message: 
 */

uint __cdecl FUN_1000f842(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  
  uVar15 = (uint)DAT_100dedac;
  if (param_1 == 0) {
    uVar15 = 0xffffffff;
  }
  else {
    uVar1 = FUN_100115a5(1,uVar15,0x15,(char *)(param_1 + 0xc));
    uVar2 = FUN_100115a5(1,uVar15,0x14,(char *)(param_1 + 0x10));
    uVar3 = FUN_100115a5(1,uVar15,0x16,(char *)(param_1 + 0x14));
    uVar4 = FUN_100115a5(1,uVar15,0x17,(char *)(param_1 + 0x18));
    uVar5 = FUN_100115a5(1,uVar15,0x18,(char *)(param_1 + 0x1c));
    FUN_1000f964(*(char **)(param_1 + 0x1c));
    uVar6 = FUN_100115a5(1,uVar15,0x50,(char *)(param_1 + 0x20));
    uVar7 = FUN_100115a5(1,uVar15,0x51,(char *)(param_1 + 0x24));
    uVar8 = FUN_100115a5(0,uVar15,0x1a,(char *)(param_1 + 0x28));
    uVar9 = FUN_100115a5(0,uVar15,0x19,(char *)(param_1 + 0x29));
    uVar10 = FUN_100115a5(0,uVar15,0x54,(char *)(param_1 + 0x2a));
    uVar11 = FUN_100115a5(0,uVar15,0x55,(char *)(param_1 + 0x2b));
    uVar12 = FUN_100115a5(0,uVar15,0x56,(char *)(param_1 + 0x2c));
    uVar13 = FUN_100115a5(0,uVar15,0x57,(char *)(param_1 + 0x2d));
    uVar14 = FUN_100115a5(0,uVar15,0x52,(char *)(param_1 + 0x2e));
    uVar15 = FUN_100115a5(0,uVar15,0x53,(char *)(param_1 + 0x2f));
    uVar15 = uVar15 | uVar1 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7 | uVar8 | uVar9 | uVar10
                      | uVar11 | uVar12 | uVar13 | uVar14;
  }
  return uVar15;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f964 FUN_1000f964
 * Signature and identifiers may be inferred. Body: 1000f964-1000f99a
 * Decompiler message: 
 */

void __cdecl FUN_1000f964(char *param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  
  cVar2 = *param_1;
  do {
    if (cVar2 == '\0') {
      return;
    }
    if ((cVar2 < '0') || ('9' < cVar2)) {
      pcVar3 = param_1;
      if (cVar2 != ';') goto LAB_1000f97b;
      do {
        pcVar1 = pcVar3 + 1;
        *pcVar3 = pcVar3[1];
        pcVar3 = pcVar1;
      } while (*pcVar1 != '\0');
    }
    else {
      *param_1 = cVar2 + -0x30;
LAB_1000f97b:
      param_1 = param_1 + 1;
    }
    cVar2 = *param_1;
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f99b FUN_1000f99b
 * Signature and identifiers may be inferred. Body: 1000f99b-1000f9e8
 * Decompiler message: 
 */

void __cdecl FUN_1000f99b(int param_1)

{
  if ((param_1 != 0) && (*(undefined **)(param_1 + 0xc) != &DAT_100dede8)) {
    FUN_100073e0(*(undefined **)(param_1 + 0xc));
    FUN_100073e0(*(undefined **)(param_1 + 0x10));
    FUN_100073e0(*(undefined **)(param_1 + 0x14));
    FUN_100073e0(*(undefined **)(param_1 + 0x18));
    FUN_100073e0(*(undefined **)(param_1 + 0x1c));
    FUN_100073e0(*(undefined **)(param_1 + 0x20));
    FUN_100073e0(*(undefined **)(param_1 + 0x24));
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f9e9 FUN_1000f9e9
 * Signature and identifiers may be inferred. Body: 1000f9e9-1000fc2d
 * Decompiler message: 
 */

undefined4 FUN_1000f9e9(void)

{
  BYTE *pBVar1;
  LPWORD pWVar2;
  byte bVar3;
  int iVar4;
  undefined2 *puVar5;
  BOOL BVar6;
  BYTE *pBVar7;
  uint uVar8;
  LPCWSTR pWVar9;
  undefined4 uVar10;
  _cpinfo local_28;
  undefined2 *local_14;
  undefined2 *local_10;
  LPCWSTR local_c;
  LPCSTR local_8;
  
  uVar10 = 0;
  local_8 = (LPCSTR)0x0;
  local_c = (LPCWSTR)0x0;
  if (DAT_100ded60 == 0) {
    PTR_DAT_10020aa4 = &DAT_10020aae;
    PTR_DAT_10020aa8 = &DAT_10020aae;
    FUN_100073e0((undefined *)DAT_100ded90);
    FUN_100073e0((undefined *)DAT_100ded94);
    DAT_100ded90 = (undefined2 *)0x0;
    DAT_100ded94 = (undefined2 *)0x0;
    return 0;
  }
  if ((DAT_100ded70 != 0) ||
     (iVar4 = FUN_100115a5(0,(uint)DAT_100deda4,0x1004,(char *)&DAT_100ded70), iVar4 == 0)) {
    puVar5 = _malloc(0x202);
    local_14 = puVar5;
    local_10 = _malloc(0x202);
    local_8 = _malloc(0x101);
    local_c = _malloc(0x202);
    if ((puVar5 != (undefined2 *)0x0) &&
       (((local_10 != (undefined2 *)0x0 && (local_8 != (LPCSTR)0x0)) && (local_c != (LPCWSTR)0x0))))
    {
      iVar4 = 0;
      do {
        local_8[iVar4] = (CHAR)iVar4;
        iVar4 = iVar4 + 1;
      } while (iVar4 < 0x100);
      BVar6 = GetCPInfo(DAT_100ded70,&local_28);
      if ((BVar6 != 0) && (local_28.MaxCharSize < 3)) {
        DAT_10020a98 = local_28.MaxCharSize & 0xffff;
        if ((1 < DAT_10020a98) && (local_28.LeadByte[0] != '\0')) {
          pBVar7 = local_28.LeadByte + 1;
          do {
            bVar3 = *pBVar7;
            if (bVar3 == 0) break;
            for (uVar8 = (uint)pBVar7[-1]; (int)uVar8 <= (int)(uint)bVar3; uVar8 = uVar8 + 1) {
              local_8[uVar8] = '\0';
              bVar3 = *pBVar7;
            }
            pBVar1 = pBVar7 + 1;
            pBVar7 = pBVar7 + 2;
          } while (*pBVar1 != 0);
        }
        BVar6 = FUN_1000d573(1,local_8,0x100,puVar5 + 1,0,0,0);
        if (BVar6 != 0) {
          *puVar5 = 0;
          iVar4 = 0;
          pWVar9 = local_c;
          do {
            *pWVar9 = (WCHAR)iVar4;
            pWVar9 = pWVar9 + 1;
            iVar4 = iVar4 + 1;
          } while (iVar4 < 0x100);
          pWVar2 = local_10 + 1;
          BVar6 = FUN_100116e3(1,local_c,0x100,pWVar2,0,0);
          if (BVar6 != 0) {
            *local_10 = 0;
            if ((1 < (int)DAT_10020a98) && (local_28.LeadByte[0] != '\0')) {
              pBVar7 = local_28.LeadByte + 1;
              do {
                if (*pBVar7 == 0) break;
                uVar8 = (uint)pBVar7[-1];
                if (uVar8 <= *pBVar7) {
                  puVar5 = local_14 + uVar8 + 1;
                  do {
                    *puVar5 = 0x8000;
                    uVar8 = uVar8 + 1;
                    puVar5 = puVar5 + 1;
                  } while ((int)uVar8 <= (int)(uint)*pBVar7);
                }
                pBVar1 = pBVar7 + 1;
                pBVar7 = pBVar7 + 2;
              } while (*pBVar1 != 0);
            }
            PTR_DAT_10020aa4 = (undefined *)(local_14 + 1);
            PTR_DAT_10020aa8 = (undefined *)pWVar2;
            if (DAT_100ded90 != (undefined2 *)0x0) {
              FUN_100073e0((undefined *)DAT_100ded90);
            }
            DAT_100ded90 = local_14;
            if (DAT_100ded94 != (undefined2 *)0x0) {
              FUN_100073e0((undefined *)DAT_100ded94);
            }
            DAT_100ded94 = local_10;
            goto LAB_1000fbc7;
          }
        }
      }
    }
  }
  FUN_100073e0((undefined *)local_14);
  FUN_100073e0((undefined *)local_10);
  uVar10 = 1;
LAB_1000fbc7:
  FUN_100073e0(local_8);
  FUN_100073e0((undefined *)local_c);
  return uVar10;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000fc40 _strcmp
 * Signature and identifiers may be inferred. Body: 1000fc40-1000fc82;1000fc84-1000fc89;1000fc8c-1000fcc3
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strcmp
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

int __cdecl _strcmp(char *_Str1,char *_Str2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  
  if (((uint)_Str1 & 3) != 0) {
    if (((uint)_Str1 & 1) != 0) {
      bVar4 = *_Str1;
      _Str1 = _Str1 + 1;
      bVar5 = bVar4 < (byte)*_Str2;
      if (bVar4 != *_Str2) goto LAB_1000fc84;
      _Str2 = _Str2 + 1;
      if (bVar4 == 0) {
        return 0;
      }
      if (((uint)_Str1 & 2) == 0) goto LAB_1000fc50;
    }
    uVar1 = *(undefined2 *)_Str1;
    _Str1 = _Str1 + 2;
    bVar4 = (byte)uVar1;
    bVar5 = bVar4 < (byte)*_Str2;
    if (bVar4 != *_Str2) goto LAB_1000fc84;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((ushort)uVar1 >> 8);
    bVar5 = bVar4 < (byte)_Str2[1];
    if (bVar4 != _Str2[1]) goto LAB_1000fc84;
    if (bVar4 == 0) {
      return 0;
    }
    _Str2 = _Str2 + 2;
  }
LAB_1000fc50:
  while( true ) {
    uVar2 = *(undefined4 *)_Str1;
    bVar4 = (byte)uVar2;
    bVar5 = bVar4 < (byte)*_Str2;
    if (bVar4 != *_Str2) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 8);
    bVar5 = bVar4 < (byte)_Str2[1];
    if (bVar4 != _Str2[1]) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 0x10);
    bVar5 = bVar4 < (byte)_Str2[2];
    if (bVar4 != _Str2[2]) break;
    bVar3 = (byte)((uint)uVar2 >> 0x18);
    if (bVar4 == 0) {
      return 0;
    }
    bVar5 = bVar3 < (byte)_Str2[3];
    if (bVar3 != _Str2[3]) break;
    _Str2 = _Str2 + 4;
    _Str1 = _Str1 + 4;
    if (bVar3 == 0) {
      return 0;
    }
  }
LAB_1000fc84:
  return (uint)bVar5 * -2 + 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000fcd0 FUN_1000fcd0
 * Signature and identifiers may be inferred. Body: 1000fcd0-1000fd0d
 * Decompiler message: 
 */

int __cdecl FUN_1000fcd0(byte *param_1,byte *param_2)

{
  byte bVar1;
  int iVar2;
  byte abStack_28 [32];
  
  abStack_28[0x1c] = 0;
  abStack_28[0x1d] = 0;
  abStack_28[0x1e] = 0;
  abStack_28[0x1f] = 0;
  abStack_28[0x18] = 0;
  abStack_28[0x19] = 0;
  abStack_28[0x1a] = 0;
  abStack_28[0x1b] = 0;
  abStack_28[0x14] = 0;
  abStack_28[0x15] = 0;
  abStack_28[0x16] = 0;
  abStack_28[0x17] = 0;
  abStack_28[0x10] = 0;
  abStack_28[0x11] = 0;
  abStack_28[0x12] = 0;
  abStack_28[0x13] = 0;
  abStack_28[0xc] = 0;
  abStack_28[0xd] = 0;
  abStack_28[0xe] = 0;
  abStack_28[0xf] = 0;
  abStack_28[8] = 0;
  abStack_28[9] = 0;
  abStack_28[10] = 0;
  abStack_28[0xb] = 0;
  abStack_28[4] = 0;
  abStack_28[5] = 0;
  abStack_28[6] = 0;
  abStack_28[7] = 0;
  abStack_28[0] = 0;
  abStack_28[1] = 0;
  abStack_28[2] = 0;
  abStack_28[3] = 0;
  while( true ) {
    bVar1 = *param_2;
    if (bVar1 == 0) break;
    param_2 = param_2 + 1;
    abStack_28[(int)(uint)bVar1 >> 3] = abStack_28[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
  }
  iVar2 = -1;
  do {
    iVar2 = iVar2 + 1;
    bVar1 = *param_1;
    if (bVar1 == 0) {
      return iVar2;
    }
    param_1 = param_1 + 1;
  } while ((abStack_28[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0);
  return iVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000fd10 FUN_1000fd10
 * Signature and identifiers may be inferred. Body: 1000fd10-1000fd49
 * Decompiler message: 
 */

byte * __cdecl FUN_1000fd10(byte *param_1,byte *param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte abStack_28 [32];
  
  abStack_28[0x1c] = 0;
  abStack_28[0x1d] = 0;
  abStack_28[0x1e] = 0;
  abStack_28[0x1f] = 0;
  abStack_28[0x18] = 0;
  abStack_28[0x19] = 0;
  abStack_28[0x1a] = 0;
  abStack_28[0x1b] = 0;
  abStack_28[0x14] = 0;
  abStack_28[0x15] = 0;
  abStack_28[0x16] = 0;
  abStack_28[0x17] = 0;
  abStack_28[0x10] = 0;
  abStack_28[0x11] = 0;
  abStack_28[0x12] = 0;
  abStack_28[0x13] = 0;
  abStack_28[0xc] = 0;
  abStack_28[0xd] = 0;
  abStack_28[0xe] = 0;
  abStack_28[0xf] = 0;
  abStack_28[8] = 0;
  abStack_28[9] = 0;
  abStack_28[10] = 0;
  abStack_28[0xb] = 0;
  abStack_28[4] = 0;
  abStack_28[5] = 0;
  abStack_28[6] = 0;
  abStack_28[7] = 0;
  abStack_28[0] = 0;
  abStack_28[1] = 0;
  abStack_28[2] = 0;
  abStack_28[3] = 0;
  while( true ) {
    bVar1 = *param_2;
    if (bVar1 == 0) break;
    param_2 = param_2 + 1;
    abStack_28[(int)(uint)bVar1 >> 3] = abStack_28[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
  }
  do {
    pbVar2 = param_1;
    bVar1 = *pbVar2;
    if (bVar1 == 0) {
      return (byte *)0x0;
    }
    param_1 = pbVar2 + 1;
  } while ((abStack_28[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0);
  return pbVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000fd4a FUN_1000fd4a
 * Signature and identifiers may be inferred. Body: 1000fd4a-1000fec6
 * Decompiler message: 
 */

undefined4 __thiscall FUN_1000fd4a(void *this,char *param_1,undefined2 *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  BOOL BVar3;
  void *extraout_ECX;
  void *extraout_ECX_00;
  
  if (DAT_100deddc == (code *)0x0) {
    iVar1 = FUN_1001047b();
    this = extraout_ECX;
    if (iVar1 == 0) {
      DAT_100deddc = FUN_100104b1;
    }
    else {
      DAT_100deddc = GetLocaleInfoA_exref;
    }
  }
  if (param_1 != (char *)0x0) {
    DAT_100dedcc = param_1;
    if (*param_1 != '\0') {
      FUN_1000fec7(this,0x10021910,0x40,(byte *)&DAT_100dedcc);
      this = extraout_ECX_00;
    }
    DAT_100dedd0 = param_1 + 0x40;
    if ((DAT_100dedd0 != (char *)0x0) && (*DAT_100dedd0 != '\0')) {
      FUN_1000fec7(this,0x10021858,0x16,(byte *)&DAT_100dedd0);
    }
    DAT_100dedd4 = 0;
    if ((DAT_100dedcc != (char *)0x0) && (*DAT_100dedcc != '\0')) {
      if ((DAT_100dedd0 == (char *)0x0) || (*DAT_100dedd0 == '\0')) {
        FUN_100101aa();
      }
      else {
        FUN_1000ff1f();
      }
      goto LAB_1000fe07;
    }
    if ((DAT_100dedd0 != (char *)0x0) && (*DAT_100dedd0 != '\0')) {
      FUN_100102bd();
      goto LAB_1000fe07;
    }
  }
  FUN_1001037a();
LAB_1000fe07:
  if ((((DAT_100dedd4 == 0) || (uVar2 = FUN_10010394((byte *)(param_1 + 0x80)), uVar2 == 0)) ||
      (BVar3 = IsValidCodePage(uVar2 & 0xffff), BVar3 == 0)) ||
     (BVar3 = IsValidLocale(DAT_100dedbc,1), BVar3 == 0)) {
    return 0;
  }
  if (param_2 != (undefined2 *)0x0) {
    *param_2 = (undefined2)DAT_100dedbc;
    param_2[1] = (undefined2)DAT_100dedd8;
    param_2[2] = (short)uVar2;
  }
  if (param_3 != 0) {
    iVar1 = (*DAT_100deddc)(DAT_100dedbc,0x1001,param_3,0x40);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = (*DAT_100deddc)(DAT_100dedd8,0x1002,param_3 + 0x40,0x40);
    if (iVar1 == 0) {
      return 0;
    }
    FUN_100118a8(uVar2,(char *)(param_3 + 0x80),10);
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000fec7 FUN_1000fec7
 * Signature and identifiers may be inferred. Body: 1000fec7-1000ff1e
 * Decompiler message: 
 */

void __thiscall FUN_1000fec7(void *this,int param_1,int param_2,byte *param_3)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  uVar2 = 1;
  if (-1 < param_2) {
    do {
      if (uVar2 == 0) {
        return;
      }
      iVar4 = (param_2 + iVar3) / 2;
      pbVar1 = *(byte **)(param_1 + iVar4 * 8);
      uVar2 = FUN_10011a50(this,*(byte **)param_3,pbVar1);
      this = pbVar1;
      if (uVar2 == 0) {
        *(int *)param_3 = param_1 + iVar4 * 8 + 4;
        this = param_3;
      }
      else if ((int)uVar2 < 0) {
        param_2 = iVar4 + -1;
      }
      else {
        iVar3 = iVar4 + 1;
      }
    } while (iVar3 <= param_2);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ff1f FUN_1000ff1f
 * Signature and identifiers may be inferred. Body: 1000ff1f-1000ffa5
 * Decompiler message: 
 */

void FUN_1000ff1f(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedcc);
  DAT_100dedc8 = (uint)(sVar1 == 3);
  sVar1 = _strlen(DAT_100dedd0);
  DAT_100dedc0 = (uint)(sVar1 == 3);
  DAT_100dedbc = 0;
  if (DAT_100dedc8 == 0) {
    DAT_100dedc4 = FUN_100105d0(DAT_100dedcc);
  }
  else {
    DAT_100dedc4 = 2;
  }
  EnumSystemLocalesA(FUN_1000ffa6,1);
  if ((((DAT_100dedd4 & 0x100) == 0) || ((DAT_100dedd4 & 0x200) == 0)) || ((DAT_100dedd4 & 7) == 0))
  {
    DAT_100dedd4 = 0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ffa6 FUN_1000ffa6
 * Signature and identifiers may be inferred. Body: 1000ffa6-100101a9
 * Decompiler message: 
 */

uint FUN_1000ffa6(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  void *this;
  void *this_00;
  void *this_01;
  byte local_7c [120];
  
  iVar1 = FUN_10010597(param_1);
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc0 != 0) & 0xfffff005) + 0x1002,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    return 1;
  }
  uVar3 = FUN_10011a50(this,DAT_100dedd0,local_7c);
  if (uVar3 == 0) {
    iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
    if (iVar2 == 0) {
      DAT_100dedd4 = 0;
      return 1;
    }
    uVar3 = FUN_10011a50(this_00,DAT_100dedcc,local_7c);
    if (uVar3 == 0) {
      DAT_100dedd4 = DAT_100dedd4 | 0x304;
      DAT_100dedd8 = iVar1;
LAB_1001004c:
      DAT_100dedbc = iVar1;
    }
    else if ((DAT_100dedd4 & 2) == 0) {
      if ((DAT_100dedc4 == (void *)0x0) ||
         (iVar2 = FUN_10011b20(DAT_100dedcc,(char *)local_7c,DAT_100dedc4), iVar2 != 0)) {
        if (((DAT_100dedd4 & 1) == 0) && (iVar2 = FUN_100103fa((short)iVar1), iVar2 != 0)) {
          DAT_100dedd4 = DAT_100dedd4 | 1;
          DAT_100dedd8 = iVar1;
        }
      }
      else {
        DAT_100dedd4 = DAT_100dedd4 | 2;
        DAT_100dedd8 = iVar1;
        pvVar4 = (void *)_strlen((char *)DAT_100dedcc);
        if (pvVar4 == DAT_100dedc4) goto LAB_1001004c;
      }
    }
  }
  if ((DAT_100dedd4 & 0x300) == 0x300) goto LAB_10010196;
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    return 1;
  }
  uVar3 = FUN_10011a50(this_01,DAT_100dedcc,local_7c);
  if (uVar3 == 0) {
    DAT_100dedd4 = DAT_100dedd4 | 0x200;
    if (((DAT_100dedc8 == 0) && (DAT_100dedc4 != (void *)0x0)) &&
       (pvVar4 = (void *)_strlen((char *)DAT_100dedcc), pvVar4 == DAT_100dedc4)) {
      iVar2 = 1;
      goto LAB_10010175;
    }
  }
  else {
    if (((DAT_100dedc8 != 0) || (DAT_100dedc4 == (void *)0x0)) ||
       (iVar2 = FUN_10011b20(DAT_100dedcc,(char *)local_7c,DAT_100dedc4), iVar2 != 0))
    goto LAB_10010196;
    iVar2 = 0;
LAB_10010175:
    iVar2 = FUN_10010419(iVar1,iVar2);
    if (iVar2 == 0) goto LAB_10010196;
  }
  DAT_100dedd4 = DAT_100dedd4 | 0x100;
  if (DAT_100dedbc == 0) {
    DAT_100dedbc = iVar1;
  }
LAB_10010196:
  return ~DAT_100dedd4 >> 2 & 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100101aa FUN_100101aa
 * Signature and identifiers may be inferred. Body: 100101aa-100101ff
 * Decompiler message: 
 */

void FUN_100101aa(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedcc);
  DAT_100dedc8 = (uint)(sVar1 == 3);
  if (sVar1 == 3) {
    DAT_100dedc4 = 2;
  }
  else {
    DAT_100dedc4 = FUN_100105d0(DAT_100dedcc);
  }
  EnumSystemLocalesA(FUN_10010200,1);
  if ((DAT_100dedd4 & 4) == 0) {
    DAT_100dedd4 = 0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010200 FUN_10010200
 * Signature and identifiers may be inferred. Body: 10010200-100102bc
 * Decompiler message: 
 */

uint FUN_10010200(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *this;
  byte local_7c [120];
  
  iVar1 = FUN_10010597(param_1);
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    return 1;
  }
  uVar3 = FUN_10011a50(this,DAT_100dedcc,local_7c);
  if (uVar3 == 0) {
    if (DAT_100dedc8 == 0) {
      iVar2 = 1;
      goto LAB_1001028c;
    }
  }
  else {
    if (((DAT_100dedc8 != 0) || (DAT_100dedc4 == (void *)0x0)) ||
       (iVar2 = FUN_10011b20(DAT_100dedcc,(char *)local_7c,DAT_100dedc4), iVar2 != 0))
    goto LAB_100102ab;
    iVar2 = 0;
LAB_1001028c:
    iVar2 = FUN_10010419(iVar1,iVar2);
    if (iVar2 == 0) goto LAB_100102ab;
  }
  DAT_100dedd4 = DAT_100dedd4 | 4;
  DAT_100dedbc = iVar1;
  DAT_100dedd8 = iVar1;
LAB_100102ab:
  return ~DAT_100dedd4 >> 2 & 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100102bd FUN_100102bd
 * Signature and identifiers may be inferred. Body: 100102bd-100102f3
 * Decompiler message: 
 */

void FUN_100102bd(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedd0);
  DAT_100dedc0 = (uint)(sVar1 == 3);
  EnumSystemLocalesA(FUN_100102f4,1);
  if ((DAT_100dedd4 & 4) == 0) {
    DAT_100dedd4 = 0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100102f4 FUN_100102f4
 * Signature and identifiers may be inferred. Body: 100102f4-10010379
 * Decompiler message: 
 */

uint FUN_100102f4(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *this;
  byte local_7c [120];
  
  iVar1 = FUN_10010597(param_1);
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc0 != 0) & 0xfffff005) + 0x1002,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    uVar3 = 1;
  }
  else {
    uVar3 = FUN_10011a50(this,DAT_100dedd0,local_7c);
    if (uVar3 == 0) {
      iVar2 = FUN_100103fa((short)iVar1);
      if (iVar2 != 0) {
        DAT_100dedd4 = DAT_100dedd4 | 4;
        DAT_100dedbc = iVar1;
        DAT_100dedd8 = iVar1;
      }
    }
    uVar3 = ~DAT_100dedd4 >> 2 & 1;
  }
  return uVar3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001037a FUN_1001037a
 * Signature and identifiers may be inferred. Body: 1001037a-10010393
 * Decompiler message: 
 */

void FUN_1001037a(void)

{
  DAT_100dedd4._0_2_ = (ushort)DAT_100dedd4 | 0x104;
  DAT_100dedd8 = GetUserDefaultLCID();
  DAT_100dedbc = DAT_100dedd8;
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010394 FUN_10010394
 * Signature and identifiers may be inferred. Body: 10010394-100103f9
 * Decompiler message: 
 */

void __cdecl FUN_10010394(byte *param_1)

{
  int iVar1;
  undefined *extraout_ECX;
  undefined4 uVar2;
  undefined *this;
  byte local_c [8];
  
  if (((param_1 == (byte *)0x0) || (*param_1 == 0)) ||
     (iVar1 = _strcmp((char *)param_1,"ACP"), iVar1 == 0)) {
    uVar2 = 0x1004;
  }
  else {
    this = &DAT_1001a490;
    iVar1 = _strcmp((char *)param_1,"OCP");
    if (iVar1 != 0) goto LAB_100103f0;
    uVar2 = 0xb;
  }
  iVar1 = (*DAT_100deddc)(DAT_100dedd8,uVar2,local_c,8);
  if (iVar1 == 0) {
    return;
  }
  param_1 = local_c;
  this = extraout_ECX;
LAB_100103f0:
  FUN_10011c21(this,param_1);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100103fa FUN_100103fa
 * Signature and identifiers may be inferred. Body: 100103fa-10010418
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100103fa(short param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_10021844;
  do {
    if (param_1 == *(short *)ppuVar1) {
      return 0;
    }
    ppuVar1 = (undefined **)((int)ppuVar1 + 2);
  } while (ppuVar1 < &PTR_s_america_10021858);
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010419 FUN_10010419
 * Signature and identifiers may be inferred. Body: 10010419-1001047a
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10010419(int param_1,int param_2)

{
  int iVar1;
  size_t sVar2;
  size_t sVar3;
  char local_7c [120];
  
  iVar1 = (*DAT_100deddc)((ushort)param_1 & 0x3ff | 0x400,1,local_7c,0x78);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = FUN_10010597(local_7c);
  if ((param_1 != iVar1) && (param_2 != 0)) {
    sVar2 = FUN_100105d0(DAT_100dedcc);
    sVar3 = _strlen(DAT_100dedcc);
    if (sVar2 == sVar3) {
      return 0;
    }
  }
  return 1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001047b FUN_1001047b
 * Signature and identifiers may be inferred. Body: 1001047b-100104b0
 * Decompiler message: 
 */

undefined4 FUN_1001047b(void)

{
  BOOL BVar1;
  _OSVERSIONINFOA local_98;
  
  local_98.dwOSVersionInfoSize = 0x94;
  BVar1 = GetVersionExA(&local_98);
  if ((BVar1 != 0) && (local_98.dwPlatformId == 2)) {
    return 1;
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100104b1 FUN_100104b1
 * Signature and identifiers may be inferred. Body: 100104b1-10010596
 * Decompiler message: 
 */

int FUN_100104b1(uint param_1,LCTYPE param_2,char *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  char *_Source;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 0x1a;
  do {
    iVar1 = (iVar2 + iVar3) / 2;
    if (param_1 == *(uint *)(&DAT_100213a0 + iVar1 * 0x2c)) {
      if (param_2 == 1) {
        _Source = &DAT_100213a4 + iVar1 * 0x2c;
      }
      else if (param_2 == 3) {
        _Source = &DAT_100213b0 + iVar1 * 0x2c;
      }
      else if (param_2 == 7) {
        _Source = &DAT_100213b8 + iVar1 * 0x2c;
      }
      else if (param_2 == 0xb) {
        _Source = &DAT_100213bc + iVar1 * 0x2c;
      }
      else if (param_2 == 0x1001) {
        _Source = *(char **)(iVar1 * 0x2c + 0x100213ac);
      }
      else if (param_2 == 0x1002) {
        _Source = *(char **)(iVar1 * 0x2c + 0x100213b4);
      }
      else {
        if (param_2 != 0x1004) break;
        _Source = &DAT_100213c4 + iVar1 * 0x2c;
      }
      if ((_Source != (char *)0x0) && (0 < param_4)) {
        _strncpy(param_3,_Source,param_4 - 1);
        param_3[param_4 + -1] = '\0';
        return 1;
      }
      break;
    }
    if (param_1 < *(uint *)(&DAT_100213a0 + iVar1 * 0x2c)) {
      iVar2 = iVar1 + -1;
    }
    else {
      iVar3 = iVar1 + 1;
    }
  } while (iVar3 <= iVar2);
  iVar2 = GetLocaleInfoA(param_1,param_2,param_3,param_4);
  return iVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010597 FUN_10010597
 * Signature and identifiers may be inferred. Body: 10010597-100105cf
 * Decompiler message: 
 */

int __cdecl FUN_10010597(char *param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = 0;
  while( true ) {
    cVar2 = *param_1;
    param_1 = param_1 + 1;
    if (cVar2 == '\0') break;
    if ((cVar2 < 'a') || ('f' < cVar2)) {
      if (('@' < cVar2) && (cVar2 < 'G')) {
        cVar2 = cVar2 + -7;
      }
    }
    else {
      cVar2 = cVar2 + -0x27;
    }
    iVar1 = (iVar1 + 0xffffffd) * 0x10 + (int)cVar2;
  }
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100105d0 FUN_100105d0
 * Signature and identifiers may be inferred. Body: 100105d0-100105f0
 * Decompiler message: 
 */

int __cdecl FUN_100105d0(char *param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    if (((cVar1 < 'A') || ('Z' < cVar1)) && ((cVar1 < 'a' || ('z' < cVar1)))) break;
    iVar2 = iVar2 + 1;
  }
  return iVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100105f1 FUN_100105f1
 * Signature and identifiers may be inferred. Body: 100105f1-10010810
 * Decompiler message: 
 */

void __cdecl FUN_100105f1(int *param_1,int *param_2)

{
  int *piVar1;
  short sVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  ushort uVar9;
  uint uVar10;
  ushort uVar11;
  byte local_28;
  undefined1 uStack_27;
  undefined2 uStack_26;
  short local_24;
  undefined2 uStack_22;
  undefined2 local_20;
  undefined1 uStack_1e;
  byte bStack_1d;
  int *local_1c;
  int local_18;
  int local_14;
  ushort *local_10;
  ushort *local_c;
  short *local_8;
  
  piVar5 = param_2;
  piVar4 = param_1;
  local_18 = 0;
  local_28 = 0;
  uStack_27 = 0;
  uStack_26 = 0;
  local_24 = 0;
  uStack_22 = 0;
  local_20 = 0;
  uStack_1e = 0;
  bStack_1d = 0;
  uVar7 = *(ushort *)((int)param_1 + 10) & 0x7fff;
  uVar10 = *(ushort *)((int)param_2 + 10) & 0x7fff;
  uVar11 = (*(ushort *)((int)param_2 + 10) ^ *(ushort *)((int)param_1 + 10)) & 0x8000;
  uVar6 = (ushort)uVar7;
  piVar1 = (int *)(uVar10 + uVar7);
  if (((uVar6 < 0x7fff) && (uVar9 = (ushort)uVar10, uVar9 < 0x7fff)) && ((ushort)piVar1 < 0xbffe)) {
    if ((ushort)piVar1 < 0x3fc0) {
LAB_10010694:
      piVar4[2] = 0;
      piVar4[1] = 0;
      *piVar4 = 0;
      return;
    }
    if (((uVar6 != 0) || (piVar1 = (int *)((int)piVar1 + 1), (param_1[2] & 0x7fffffffU) != 0)) ||
       ((uVar6 = 0, param_1[1] != 0 || (*param_1 != 0)))) {
      param_1 = piVar1;
      if (((uVar9 == 0) && (param_1 = (int *)((int)param_1 + 1), (param_2[2] & 0x7fffffffU) == 0))
         && ((param_2[1] == 0 && (*param_2 == 0)))) goto LAB_10010694;
      local_14 = 0;
      local_8 = &local_24;
      param_2 = (int *)0x5;
      do {
        if (0 < (int)param_2) {
          local_c = (ushort *)(local_14 * 2 + (int)piVar4);
          local_10 = (ushort *)(piVar5 + 2);
          local_1c = param_2;
          do {
            iVar8 = FUN_1000df84(*(uint *)(local_8 + -2),(uint)*local_c * (uint)*local_10,
                                 (uint *)(local_8 + -2));
            if (iVar8 != 0) {
              *local_8 = *local_8 + 1;
            }
            local_c = local_c + 1;
            local_10 = local_10 + -1;
            local_1c = (int *)((int)local_1c + -1);
          } while (local_1c != (int *)0x0);
        }
        local_8 = local_8 + 1;
        local_14 = local_14 + 1;
        param_2 = (int *)((int)param_2 + -1);
      } while (0 < (int)param_2);
      param_1 = (int *)((int)param_1 + 0xc002);
      if ((short)(ushort)param_1 < 1) {
LAB_10010748:
        param_1._0_2_ = (ushort)param_1 - 1;
        if ((short)(ushort)param_1 < 0) {
          iVar8 = -(int)(short)(ushort)param_1;
          param_1._0_2_ = (ushort)param_1 + (short)iVar8;
          do {
            if ((local_28 & 1) != 0) {
              local_18 = local_18 + 1;
            }
            FUN_1000e031((uint *)&local_28);
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
          if (local_18 != 0) {
            local_28 = local_28 | 1;
          }
        }
      }
      else {
        do {
          if ((bStack_1d & 0x80) != 0) break;
          FUN_1000e003((uint *)&local_28);
          param_1 = (int *)((int)param_1 + 0xffff);
        } while (0 < (short)(ushort)param_1);
        if ((short)(ushort)param_1 < 1) goto LAB_10010748;
      }
      if ((0x8000 < CONCAT11(uStack_27,local_28)) ||
         (sVar2 = CONCAT11(bStack_1d,uStack_1e), iVar3 = CONCAT22(local_20,uStack_22),
         iVar8 = CONCAT22(local_24,uStack_26),
         (CONCAT22(uStack_26,CONCAT11(uStack_27,local_28)) & 0x1ffff) == 0x18000)) {
        if (CONCAT22(local_24,uStack_26) == -1) {
          iVar8 = 0;
          if (CONCAT22(local_20,uStack_22) == -1) {
            if (CONCAT11(bStack_1d,uStack_1e) == -1) {
              param_1._0_2_ = (ushort)param_1 + 1;
              sVar2 = -0x8000;
              iVar3 = 0;
              iVar8 = 0;
            }
            else {
              sVar2 = CONCAT11(bStack_1d,uStack_1e) + 1;
              iVar3 = 0;
              iVar8 = 0;
            }
          }
          else {
            sVar2 = CONCAT11(bStack_1d,uStack_1e);
            iVar3 = CONCAT22(local_20,uStack_22) + 1;
          }
        }
        else {
          iVar8 = CONCAT22(local_24,uStack_26) + 1;
          sVar2 = CONCAT11(bStack_1d,uStack_1e);
          iVar3 = CONCAT22(local_20,uStack_22);
        }
      }
      local_24 = (short)((uint)iVar8 >> 0x10);
      uStack_26 = (undefined2)iVar8;
      local_20 = (undefined2)((uint)iVar3 >> 0x10);
      uStack_22 = (undefined2)iVar3;
      bStack_1d = (byte)((ushort)sVar2 >> 8);
      uStack_1e = (undefined1)sVar2;
      if (0x7ffe < (ushort)param_1) goto LAB_100107f1;
      uVar6 = (ushort)param_1 | uVar11;
      *(undefined2 *)piVar4 = uStack_26;
      *(uint *)((int)piVar4 + 2) = CONCAT22(uStack_22,local_24);
      *(uint *)((int)piVar4 + 6) = CONCAT13(bStack_1d,CONCAT12(uStack_1e,local_20));
    }
    *(ushort *)((int)piVar4 + 10) = uVar6;
  }
  else {
LAB_100107f1:
    piVar4[1] = 0;
    *piVar4 = 0;
    piVar4[2] = (-(uint)(uVar11 != 0) & 0x80000000) + 0x7fff8000;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010811 FUN_10010811
 * Signature and identifiers may be inferred. Body: 10010811-1001088c
 * Decompiler message: 
 */

void __cdecl FUN_10010811(int *param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  undefined **ppuVar3;
  undefined **ppuVar4;
  undefined2 local_10;
  undefined4 local_e;
  undefined2 uStack_a;
  undefined *puStack_8;
  
  ppuVar3 = &PTR_s_November_10021bb0;
  if (param_2 != 0) {
    if ((int)param_2 < 0) {
      param_2 = -param_2;
      ppuVar3 = (undefined **)0x10021d10;
    }
    if (param_3 == 0) {
      *(undefined2 *)param_1 = 0;
    }
    while (param_2 != 0) {
      ppuVar3 = ppuVar3 + 0x15;
      uVar1 = (int)param_2 >> 3;
      uVar2 = param_2 & 7;
      param_2 = uVar1;
      if (uVar2 != 0) {
        ppuVar4 = ppuVar3 + uVar2 * 3;
        if (0x7fff < *(ushort *)(ppuVar3 + uVar2 * 3)) {
          local_10 = SUB42(*ppuVar4,0);
          local_e._0_2_ = (undefined2)((uint)*ppuVar4 >> 0x10);
          local_e._2_2_ = SUB42(ppuVar4[1],0);
          uStack_a = (undefined2)((uint)ppuVar4[1] >> 0x10);
          puStack_8 = ppuVar4[2];
          local_e = CONCAT22(local_e._2_2_,(undefined2)local_e) + -1;
          ppuVar4 = (undefined **)&local_10;
        }
        FUN_100105f1(param_1,(int *)ppuVar4);
      }
    }
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001088d FUN_1001088d
 * Signature and identifiers may be inferred. Body: 1001088d-100108bd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001088d(int *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((*(byte *)(param_1 + 3) & 0x40) == 0) {
    FUN_1000bff5((uint)param_1);
    uVar1 = FUN_100108be(param_1);
    FUN_1000c047((uint)param_1);
  }
  else {
    param_1[3] = 0;
  }
  return uVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100108be FUN_100108be
 * Signature and identifiers may be inferred. Body: 100108be-10010909
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100108be(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0xffffffff;
  if ((*(byte *)(param_1 + 3) & 0x83) != 0) {
    uVar2 = FUN_1000edb0(param_1);
    FUN_10011e51(param_1);
    iVar1 = FUN_10011d71(param_1[4]);
    if (iVar1 < 0) {
      uVar2 = 0xffffffff;
    }
    else if ((undefined *)param_1[7] != (undefined *)0x0) {
      FUN_100073e0((undefined *)param_1[7]);
      param_1[7] = 0;
    }
  }
  param_1[3] = 0;
  return uVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001090a FUN_1001090a
 * Signature and identifiers may be inferred. Body: 1001090a-1001099c
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001090a(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  DWORD *pDVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (DAT_100e063c <= param_1) {
LAB_1001098b:
    pDVar3 = FUN_1000e938();
    *pDVar3 = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) goto LAB_1001098b;
  FUN_1000ec51(param_1);
  if ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)FUN_1000eb68(param_1);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    else {
      DVar2 = 0;
    }
    uVar5 = 0;
    if (DVar2 == 0) goto LAB_10010980;
    pDVar3 = FUN_1000e941();
    *pDVar3 = DVar2;
  }
  pDVar3 = FUN_1000e938();
  *pDVar3 = 9;
  uVar5 = 0xffffffff;
LAB_10010980:
  FUN_1000ecb0(param_1);
  return uVar5;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001099d FUN_1001099d
 * Signature and identifiers may be inferred. Body: 1001099d-10010a2b
 * Decompiler message: 
 */

undefined1 * FUN_1001099d(void)

{
  size_t sVar1;
  size_t sVar2;
  undefined1 *puVar3;
  uint *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined1 *puVar7;
  uint *puVar8;
  undefined4 *puVar9;
  int local_8;
  
  puVar9 = (undefined4 *)PTR_PTR_10021b18;
  iVar5 = 0;
  local_8 = 7;
  puVar6 = (undefined4 *)PTR_PTR_10021b18;
  do {
    sVar1 = _strlen((char *)puVar6[7]);
    sVar2 = _strlen((char *)*puVar6);
    puVar6 = puVar6 + 1;
    local_8 = local_8 + -1;
    iVar5 = sVar2 + iVar5 + 2 + sVar1;
  } while (local_8 != 0);
  puVar3 = _malloc(iVar5 + 1);
  if (puVar3 != (undefined1 *)0x0) {
    iVar5 = 7;
    puVar7 = puVar3;
    do {
      *puVar7 = 0x3a;
      puVar4 = FUN_1000b6f0((uint *)(puVar7 + 1),(uint *)*puVar9);
      sVar1 = _strlen((char *)puVar4);
      puVar7 = (undefined1 *)((int)(puVar7 + 1) + sVar1);
      *puVar7 = 0x3a;
      puVar8 = (uint *)(puVar7 + 1);
      puVar4 = FUN_1000b6f0(puVar8,(uint *)puVar9[7]);
      sVar1 = _strlen((char *)puVar4);
      puVar7 = (undefined1 *)((int)puVar8 + sVar1);
      puVar9 = puVar9 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    *puVar7 = 0;
  }
  return puVar3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010a2c FUN_10010a2c
 * Signature and identifiers may be inferred. Body: 10010a2c-10010ac0
 * Decompiler message: 
 */

undefined1 * FUN_10010a2c(void)

{
  undefined *puVar1;
  size_t sVar2;
  size_t sVar3;
  undefined1 *puVar4;
  uint *puVar5;
  int iVar6;
  undefined1 *puVar7;
  uint *puVar8;
  undefined4 *puVar9;
  int local_c;
  int local_8;
  
  puVar1 = PTR_PTR_10021b18;
  local_8 = 0;
  local_c = 0xc;
  puVar9 = (undefined4 *)(PTR_PTR_10021b18 + 0x38);
  do {
    sVar2 = _strlen((char *)puVar9[0xc]);
    sVar3 = _strlen((char *)*puVar9);
    puVar9 = puVar9 + 1;
    local_c = local_c + -1;
    local_8 = sVar3 + local_8 + 2 + sVar2;
  } while (local_c != 0);
  puVar4 = _malloc(local_8 + 1);
  if (puVar4 != (undefined1 *)0x0) {
    puVar9 = (undefined4 *)(puVar1 + 0x68);
    iVar6 = 0xc;
    puVar7 = puVar4;
    do {
      *puVar7 = 0x3a;
      puVar5 = FUN_1000b6f0((uint *)(puVar7 + 1),(uint *)puVar9[-0xc]);
      sVar2 = _strlen((char *)puVar5);
      puVar7 = (undefined1 *)((int)(puVar7 + 1) + sVar2);
      *puVar7 = 0x3a;
      puVar8 = (uint *)(puVar7 + 1);
      puVar5 = FUN_1000b6f0(puVar8,(uint *)*puVar9);
      sVar2 = _strlen((char *)puVar5);
      puVar7 = (undefined1 *)((int)puVar8 + sVar2);
      puVar9 = puVar9 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    *puVar7 = 0;
  }
  return puVar4;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010ac1 FUN_10010ac1
 * Signature and identifiers may be inferred. Body: 10010ac1-10010cf2
 * Decompiler message: 
 */

undefined4 * FUN_10010ac1(void)

{
  undefined *puVar1;
  size_t sVar2;
  size_t sVar3;
  size_t sVar4;
  size_t sVar5;
  size_t sVar6;
  undefined4 *puVar7;
  uint *puVar8;
  undefined4 *puVar9;
  int iVar10;
  uint *puVar11;
  int local_14;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 *local_8;
  
  puVar1 = PTR_PTR_10021b18;
  iVar10 = 0;
  local_c = (undefined4 *)PTR_PTR_10021b18;
  local_10 = (undefined4 *)0x7;
  do {
    sVar2 = _strlen((char *)local_c[7]);
    sVar3 = _strlen((char *)*local_c);
    local_c = local_c + 1;
    local_10 = (undefined4 *)((int)local_10 + -1);
    iVar10 = sVar3 + iVar10 + 2 + sVar2;
  } while (local_10 != (undefined4 *)0x0);
  local_c = (undefined4 *)(puVar1 + 0x38);
  local_10 = (undefined4 *)0xc;
  do {
    sVar2 = _strlen((char *)local_c[0xc]);
    sVar3 = _strlen((char *)*local_c);
    local_c = local_c + 1;
    local_10 = (undefined4 *)((int)local_10 + -1);
    iVar10 = sVar3 + iVar10 + 2 + sVar2;
  } while (local_10 != (undefined4 *)0x0);
  sVar2 = _strlen(*(char **)(puVar1 + 0x98));
  sVar3 = _strlen(*(char **)(puVar1 + 0x9c));
  sVar4 = _strlen(*(char **)(puVar1 + 0xa0));
  sVar5 = _strlen(*(char **)(puVar1 + 0xa4));
  sVar6 = _strlen(*(char **)(puVar1 + 0xa8));
  puVar7 = _malloc(sVar3 + iVar10 + sVar2 + sVar4 + sVar5 + sVar6 + 0xb1);
  if (puVar7 != (undefined4 *)0x0) {
    puVar11 = puVar7 + 0x2b;
    FUN_1000cd00(puVar7,(undefined4 *)PTR_PTR_10021b18,0xac);
    local_8 = (undefined4 *)(puVar1 + 0x1c);
    local_14 = 7;
    local_10 = puVar7;
    do {
      *local_10 = puVar11;
      puVar8 = FUN_1000b6f0(puVar11,(uint *)local_8[-7]);
      sVar2 = _strlen((char *)puVar8);
      puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
      *(uint **)(((int)puVar7 - (int)puVar1) + (int)local_8) = puVar11;
      puVar8 = FUN_1000b6f0(puVar11,(uint *)*local_8);
      sVar2 = _strlen((char *)puVar8);
      local_10 = local_10 + 1;
      local_8 = local_8 + 1;
      local_14 = local_14 + -1;
      puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
    } while (local_14 != 0);
    local_10 = puVar7 + 0x1a;
    local_14 = 0xc;
    puVar9 = (undefined4 *)(puVar1 + 0x38);
    do {
      *(uint **)((int)puVar9 + ((int)puVar7 - (int)puVar1)) = puVar11;
      puVar8 = FUN_1000b6f0(puVar11,(uint *)*puVar9);
      sVar2 = _strlen((char *)puVar8);
      puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
      *local_10 = puVar11;
      puVar8 = FUN_1000b6f0(puVar11,(uint *)puVar9[0xc]);
      sVar2 = _strlen((char *)puVar8);
      puVar9 = puVar9 + 1;
      local_10 = local_10 + 1;
      local_14 = local_14 + -1;
      puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
    } while (local_14 != 0);
    puVar7[0x26] = puVar11;
    puVar8 = FUN_1000b6f0(puVar11,*(uint **)(puVar1 + 0x98));
    sVar2 = _strlen((char *)puVar8);
    puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
    puVar7[0x27] = puVar11;
    puVar8 = FUN_1000b6f0(puVar11,*(uint **)(puVar1 + 0x9c));
    sVar2 = _strlen((char *)puVar8);
    puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
    puVar7[0x28] = puVar11;
    puVar8 = FUN_1000b6f0(puVar11,*(uint **)(puVar1 + 0xa0));
    sVar2 = _strlen((char *)puVar8);
    puVar11 = (uint *)((int)puVar11 + sVar2 + 1);
    puVar7[0x29] = puVar11;
    puVar8 = FUN_1000b6f0(puVar11,*(uint **)(puVar1 + 0xa4));
    sVar2 = _strlen((char *)puVar8);
    puVar7[0x2a] = sVar2 + 1 + (int)puVar11;
  }
  return puVar7;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010cf3 gap_routine_10010cf3
 * Signature and identifiers may be inferred. Body: 10010cf3-10010d0d
 * Decompiler message: 
 */

void gap_routine_10010cf3(byte *param_1,uint param_2,byte *param_3,int *param_4)

{
  FUN_10010d0e(param_1,param_2,param_3,param_4,(undefined *)0x0);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010d0e FUN_10010d0e
 * Signature and identifiers may be inferred. Body: 10010d0e-10010e07
 * Decompiler message: 
 */

int __cdecl FUN_10010d0e(byte *param_1,uint param_2,byte *param_3,int *param_4,undefined *param_5)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  bool bVar4;
  uint local_8;
  
  local_8 = param_2;
  InterlockedIncrement(&DAT_100deef0);
  bVar4 = DAT_100deee0 == 0;
  if (!bVar4) {
    InterlockedDecrement(&DAT_100deef0);
    FUN_10009fed(0x13);
  }
  pbVar2 = param_3;
  if (param_5 == (undefined *)0x0) {
    param_5 = PTR_PTR_10021b18;
  }
  while ((local_8 != 0 && (bVar1 = *pbVar2, bVar1 != 0))) {
    if (bVar1 == 0x25) {
      pbVar3 = pbVar2 + 1;
      bVar1 = *pbVar3;
      if (bVar1 == 0x23) {
        pbVar3 = pbVar2 + 2;
      }
      DAT_100deecc = (uint)(bVar1 == 0x23);
      FUN_10010e08(*pbVar3,param_4,(byte *)&param_1,&local_8,(int)param_5);
    }
    else {
      if (((PTR_DAT_10020aa4[(uint)bVar1 * 2 + 1] & 0x80) != 0) && (1 < local_8)) {
        *param_1 = bVar1;
        param_1 = param_1 + 1;
        pbVar2 = pbVar2 + 1;
        local_8 = local_8 - 1;
      }
      *param_1 = *pbVar2;
      param_1 = param_1 + 1;
      local_8 = local_8 - 1;
      pbVar3 = pbVar2;
    }
    pbVar2 = pbVar3 + 1;
  }
  if (bVar4) {
    InterlockedDecrement(&DAT_100deef0);
  }
  else {
    FUN_1000a04e(0x13);
  }
  if (local_8 == 0) {
    return 0;
  }
  *param_1 = 0;
  return param_2 - local_8;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010e08 FUN_10010e08
 * Signature and identifiers may be inferred. Body: 10010e08-100111f6
 * Decompiler message: 
 */

void __cdecl FUN_10010e08(char param_1,int *param_2,byte *param_3,uint *param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  uint uVar5;
  char *pcVar6;
  
  if (param_1 < '[') {
    if (param_1 != 'Z') {
      if ('M' < param_1) {
        if (param_1 == 'S') {
          uVar5 = 2;
          iVar2 = *param_2;
        }
        else {
          if (param_1 == 'U') {
            iVar3 = param_2[6];
          }
          else {
            if (param_1 != 'W') {
              if (param_1 == 'X') {
                DAT_100deecc = 0;
                pbVar4 = *(byte **)(param_5 + 0xa8);
                goto LAB_1001118e;
              }
              if (param_1 != 'Y') {
                return;
              }
              uVar5 = 4;
              iVar2 = (param_2[5] / 100 + 0x13) * 100 + param_2[5] % 100;
              goto LAB_10010f44;
            }
            if (param_2[6] == 0) {
              iVar3 = 6;
            }
            else {
              iVar3 = param_2[6] + -1;
            }
          }
          iVar1 = param_2[7];
          if (iVar1 < iVar3) {
            iVar2 = 0;
          }
          else {
            iVar2 = iVar1 / 7;
            if (iVar3 <= iVar1 % 7) {
              iVar2 = iVar2 + 1;
            }
          }
          uVar5 = 2;
        }
        goto LAB_10010f44;
      }
      if (param_1 == 'M') {
        uVar5 = 2;
        iVar2 = param_2[1];
        goto LAB_10010f44;
      }
      if (param_1 == '%') {
        **(undefined1 **)param_3 = 0x25;
        *(int *)param_3 = *(int *)param_3 + 1;
        *param_4 = *param_4 - 1;
        return;
      }
      if (param_1 == 'A') {
        pcVar6 = *(char **)(param_5 + 0x1c + param_2[6] * 4);
        goto LAB_100111ea;
      }
      if (param_1 == 'B') {
        pcVar6 = *(char **)(param_5 + 0x68 + param_2[4] * 4);
        goto LAB_100111ea;
      }
      if (param_1 == 'H') {
        uVar5 = 2;
        iVar2 = param_2[2];
        goto LAB_10010f44;
      }
      if (param_1 != 'I') {
        return;
      }
      iVar2 = param_2[2] % 0xc;
      if (iVar2 == 0) {
        iVar2 = 0xc;
      }
LAB_10010e71:
      uVar5 = 2;
LAB_10010f44:
      DAT_100deedc = DAT_100deecc;
      FUN_1001121e(iVar2,uVar5,(int *)param_3,param_4);
      return;
    }
  }
  else {
    if (param_1 < 'n') {
      if (param_1 == 'm') {
        iVar2 = param_2[4];
        uVar5 = 2;
      }
      else {
        if (param_1 == 'a') {
          pcVar6 = *(char **)(param_5 + param_2[6] * 4);
          goto LAB_100111ea;
        }
        if (param_1 == 'b') {
          pcVar6 = *(char **)(param_5 + 0x38 + param_2[4] * 4);
          goto LAB_100111ea;
        }
        if (param_1 == 'c') {
          if (DAT_100deecc == 0) {
            pbVar4 = *(byte **)(param_5 + 0xa0);
          }
          else {
            DAT_100deecc = 0;
            pbVar4 = *(byte **)(param_5 + 0xa4);
          }
          FUN_100112d6(pbVar4,(int)param_2,param_3,param_4,param_5);
          if (*param_4 == 0) {
            return;
          }
          **(undefined1 **)param_3 = 0x20;
          *(int *)param_3 = *(int *)param_3 + 1;
          *param_4 = *param_4 - 1;
          pbVar4 = *(byte **)(param_5 + 0xa8);
          goto LAB_1001118e;
        }
        if (param_1 == 'd') {
          uVar5 = 2;
          iVar2 = param_2[3];
          goto LAB_10010f44;
        }
        if (param_1 != 'j') {
          return;
        }
        iVar2 = param_2[7];
        uVar5 = 3;
      }
      iVar2 = iVar2 + 1;
      goto LAB_10010f44;
    }
    if (param_1 == 'p') {
      if (param_2[2] < 0xc) {
        pcVar6 = *(char **)(param_5 + 0x98);
      }
      else {
        pcVar6 = *(char **)(param_5 + 0x9c);
      }
      goto LAB_100111ea;
    }
    if (param_1 == 'w') {
      uVar5 = 1;
      iVar2 = param_2[6];
      goto LAB_10010f44;
    }
    if (param_1 == 'x') {
      if (DAT_100deecc == 0) {
        pbVar4 = *(byte **)(param_5 + 0xa0);
      }
      else {
        DAT_100deecc = 0;
        pbVar4 = *(byte **)(param_5 + 0xa4);
      }
LAB_1001118e:
      FUN_100112d6(pbVar4,(int)param_2,param_3,param_4,param_5);
      return;
    }
    if (param_1 == 'y') {
      iVar2 = param_2[5] % 100;
      goto LAB_10010e71;
    }
    if (param_1 != 'z') {
      return;
    }
  }
  FUN_10011e7c();
  pcVar6 = (&PTR_DAT_10021f58)[param_2[8] != 0];
LAB_100111ea:
  FUN_100111f7(pcVar6,(int *)param_3,(int *)param_4);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100111f7 FUN_100111f7
 * Signature and identifiers may be inferred. Body: 100111f7-1001121d
 * Decompiler message: 
 */

void __cdecl FUN_100111f7(char *param_1,int *param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = *param_3;
  for (; (iVar1 != 0 && (*param_1 != '\0')); param_1 = param_1 + 1) {
    *(char *)*param_2 = *param_1;
    *param_2 = *param_2 + 1;
    *param_3 = *param_3 + -1;
    iVar1 = *param_3;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001121e FUN_1001121e
 * Signature and identifiers may be inferred. Body: 1001121e-1001128c
 * Decompiler message: 
 */

void __cdecl FUN_1001121e(int param_1,uint param_2,int *param_3,uint *param_4)

{
  int iVar1;
  undefined4 local_8;
  
  local_8 = 0;
  if (DAT_100deedc == 0) {
    if (param_2 < *param_4) {
      iVar1 = param_2 - 1;
      if (param_2 != 0) {
        do {
          *(char *)(*param_3 + iVar1) = (char)(param_1 % 10) + '0';
          param_1 = param_1 / 10;
          local_8 = local_8 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != -1);
      }
      *param_3 = *param_3 + local_8;
      *param_4 = *param_4 - local_8;
    }
    else {
      *param_4 = 0;
    }
  }
  else {
    FUN_1001128d(param_1,param_3,param_4);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001128d FUN_1001128d
 * Signature and identifiers may be inferred. Body: 1001128d-100112d5
 * Decompiler message: 
 */

void __cdecl FUN_1001128d(int param_1,int *param_2,uint *param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar3 = (char *)*param_2;
  do {
    if (*param_3 < 2) break;
    *pcVar3 = (char)(param_1 % 10) + '0';
    pcVar3 = pcVar3 + 1;
    param_1 = param_1 / 10;
    *param_3 = *param_3 - 1;
  } while (0 < param_1);
  pcVar2 = (char *)*param_2;
  *param_2 = (int)pcVar3;
  pcVar3 = pcVar3 + -1;
  do {
    cVar1 = *pcVar3;
    *pcVar3 = *pcVar2;
    pcVar3 = pcVar3 + -1;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (pcVar2 < pcVar3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100112d6 FUN_100112d6
 * Signature and identifiers may be inferred. Body: 100112d6-100115a4
 * Decompiler message: 
 */

void __cdecl FUN_100112d6(byte *param_1,int param_2,byte *param_3,uint *param_4,int param_5)

{
  byte bVar1;
  byte *pbVar2;
  uint *puVar3;
  uint uVar4;
  byte *pbVar5;
  void *pvVar6;
  void *this;
  char *this_00;
  
  puVar3 = param_4;
  pbVar2 = param_3;
  bVar1 = *param_1;
  do {
    if ((bVar1 == 0) || (*puVar3 == 0)) {
      return;
    }
    DAT_100deedc = 0;
    bVar1 = *param_1;
    this = (void *)0x0;
    pbVar5 = param_1 + 1;
    do {
      param_3 = pbVar5;
      pvVar6 = this;
      this = (void *)((int)pvVar6 + 1);
      pbVar5 = param_3 + 1;
    } while (*param_3 == bVar1);
    if ((char)bVar1 < 'e') {
      if (bVar1 == 100) {
        if (pvVar6 == (void *)0x0) {
          DAT_100deedc = 1;
        }
        else if (pvVar6 != (void *)0x1) {
          if (pvVar6 == (void *)0x2) {
            param_4._0_1_ = 'a';
          }
          else {
            if (pvVar6 != (void *)0x3) goto LAB_1001135a;
            param_4._0_1_ = 'A';
          }
          goto LAB_10011590;
        }
        param_4._0_1_ = 'd';
        goto LAB_10011590;
      }
      if (bVar1 != 0x27) {
        if (bVar1 != 0x41) {
          if (bVar1 == 0x48) {
            if (pvVar6 == (void *)0x0) {
              DAT_100deedc = 1;
            }
            else if (this != (void *)0x2) goto LAB_1001135a;
            param_4._0_1_ = 'H';
            goto LAB_10011590;
          }
          if (bVar1 == 0x4d) {
            if (pvVar6 == (void *)0x0) {
              DAT_100deedc = 1;
            }
            else if (pvVar6 != (void *)0x1) {
              if (pvVar6 == (void *)0x2) {
                param_4._0_1_ = 'b';
              }
              else {
                if (pvVar6 != (void *)0x3) goto LAB_1001135a;
                param_4._0_1_ = 'B';
              }
              goto LAB_10011590;
            }
            param_4._0_1_ = 'm';
            goto LAB_10011590;
          }
          if (bVar1 != 0x61) goto LAB_1001135a;
        }
        this_00 = "am/pm";
        uVar4 = FUN_10011a50(this,param_1,(byte *)"am/pm");
        if (uVar4 == 0) {
          param_3 = param_1 + 5;
        }
        else {
          uVar4 = FUN_10011a50(this_00,param_1,&DAT_1001a5bc);
          if (uVar4 == 0) {
            param_3 = param_1 + 3;
          }
        }
        param_4._0_1_ = 'p';
        goto LAB_10011590;
      }
      if (((uint)this & 1) == 0) {
        param_3 = param_1 + (int)this;
      }
      else {
        param_3 = param_1 + (int)this;
        while( true ) {
          bVar1 = *param_3;
          if ((bVar1 == 0) || (*puVar3 == 0)) goto LAB_10011380;
          if (bVar1 == 0x27) break;
          if (((PTR_DAT_10020aa4[(uint)bVar1 * 2 + 1] & 0x80) != 0) && (1 < *puVar3)) {
            **(byte **)pbVar2 = bVar1;
            *(int *)pbVar2 = *(int *)pbVar2 + 1;
            param_3 = param_3 + 1;
            *puVar3 = *puVar3 - 1;
          }
          **(byte **)pbVar2 = *param_3;
          *(int *)pbVar2 = *(int *)pbVar2 + 1;
          param_3 = param_3 + 1;
          *puVar3 = *puVar3 - 1;
        }
        param_3 = param_3 + 1;
      }
    }
    else {
      if (bVar1 == 0x68) {
        if (pvVar6 == (void *)0x0) {
          DAT_100deedc = 1;
        }
        else if (this != (void *)0x2) goto LAB_1001135a;
        param_4._0_1_ = 'I';
      }
      else if (bVar1 == 0x6d) {
        if (pvVar6 == (void *)0x0) {
          DAT_100deedc = 1;
        }
        else if (this != (void *)0x2) goto LAB_1001135a;
        param_4._0_1_ = 'M';
      }
      else if (bVar1 == 0x73) {
        if (pvVar6 == (void *)0x0) {
          DAT_100deedc = 1;
        }
        else if (this != (void *)0x2) goto LAB_1001135a;
        param_4._0_1_ = 'S';
      }
      else {
        if (bVar1 == 0x74) {
          if (*(int *)(param_2 + 8) < 0xc) {
            pbVar5 = *(byte **)(param_5 + 0x98);
          }
          else {
            pbVar5 = *(byte **)(param_5 + 0x9c);
          }
          while ((0 < (int)this && (*puVar3 != 0))) {
            if (((PTR_DAT_10020aa4[(uint)*pbVar5 * 2 + 1] & 0x80) != 0) && (1 < *puVar3)) {
              **(byte **)pbVar2 = *pbVar5;
              *(int *)pbVar2 = *(int *)pbVar2 + 1;
              pbVar5 = pbVar5 + 1;
              *puVar3 = *puVar3 - 1;
            }
            **(byte **)pbVar2 = *pbVar5;
            *(int *)pbVar2 = *(int *)pbVar2 + 1;
            pbVar5 = pbVar5 + 1;
            *puVar3 = *puVar3 - 1;
            this = (void *)((int)this + -1);
          }
          goto LAB_10011380;
        }
        if (bVar1 != 0x79) {
LAB_1001135a:
          if ((PTR_DAT_10020aa4[(uint)bVar1 * 2 + 1] & 0x80) != 0) {
            **(byte **)pbVar2 = bVar1;
            *(int *)pbVar2 = *(int *)pbVar2 + 1;
            *puVar3 = *puVar3 - 1;
            param_1 = param_1 + 1;
          }
          **(byte **)pbVar2 = *param_1;
          *(int *)pbVar2 = *(int *)pbVar2 + 1;
          param_3 = param_1 + 1;
          *puVar3 = *puVar3 - 1;
          goto LAB_10011380;
        }
        if (pvVar6 == (void *)0x1) {
          param_4._0_1_ = 'y';
        }
        else {
          if (pvVar6 != (void *)0x3) goto LAB_1001135a;
          param_4._0_1_ = 'Y';
        }
      }
LAB_10011590:
      FUN_10010e08((char)param_4,(int *)param_2,pbVar2,puVar3,param_5);
    }
LAB_10011380:
    bVar1 = *param_3;
    param_1 = param_3;
  } while( true );
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100115a5 FUN_100115a5
 * Signature and identifiers may be inferred. Body: 100115a5-100116dc
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100115a5(int param_1,LCID param_2,LCTYPE param_3,char *param_4)

{
  byte bVar1;
  bool bVar2;
  size_t sVar3;
  DWORD DVar4;
  CHAR *_Source;
  char *_Dest;
  int iVar5;
  uint uVar6;
  void *extraout_ECX;
  undefined *puVar7;
  void *this;
  byte *pbVar8;
  CHAR local_84 [128];
  
  if (param_1 != 1) {
    if (param_1 != 0) {
      return 0xffffffff;
    }
    pbVar8 = &DAT_100dede0;
    iVar5 = FUN_10012454(param_2,param_3,(LPWSTR)&DAT_100dede0,4,0);
    if (iVar5 != 0) {
      *param_4 = '\0';
      this = extraout_ECX;
      while( true ) {
        bVar1 = *pbVar8;
        if (DAT_10020a98 < 2) {
          uVar6 = (byte)PTR_DAT_10020aa4[(uint)bVar1 * 2] & 4;
          puVar7 = PTR_DAT_10020aa4;
        }
        else {
          puVar7 = (undefined *)0x0;
          uVar6 = FUN_1000af1a(this,(uint)bVar1,4);
        }
        if (uVar6 == 0) break;
        this = (void *)CONCAT31((int3)((uint)puVar7 >> 8),10);
        pbVar8 = pbVar8 + 2;
        *param_4 = *param_4 * '\n' + bVar1 + -0x30;
        if (0x100dede7 < (int)pbVar8) {
          return 0;
        }
      }
      return 0;
    }
    return 0xffffffff;
  }
  _Source = local_84;
  bVar2 = false;
  sVar3 = FUN_10012567(param_2,param_3,local_84,0x80,0);
  if (sVar3 == 0) {
    DVar4 = GetLastError();
    if (DVar4 != 0x7a) {
      return 0xffffffff;
    }
    sVar3 = FUN_10012567(param_2,param_3,(LPSTR)0x0,0,0);
    if (sVar3 == 0) {
      return 0xffffffff;
    }
    _Source = _malloc(sVar3);
    if (_Source == (LPSTR)0x0) {
      return 0xffffffff;
    }
    bVar2 = true;
    sVar3 = FUN_10012567(param_2,param_3,_Source,sVar3,0);
    if (sVar3 == 0) goto LAB_10011643;
  }
  _Dest = _malloc(sVar3);
  *(char **)param_4 = _Dest;
  if (_Dest != (char *)0x0) {
    _strncpy(_Dest,_Source,sVar3);
    if (bVar2) {
      FUN_100073e0(_Source);
    }
    return 0;
  }
  if (!bVar2) {
    return 0xffffffff;
  }
LAB_10011643:
  FUN_100073e0(_Source);
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100116e3 FUN_100116e3
 * Signature and identifiers may be inferred. Body: 100116e3-100117ce;100117e2-1001182b;10011837-100118a7
 * Decompiler message: 
 */

BOOL __cdecl
FUN_100116e3(DWORD param_1,LPCWSTR param_2,int param_3,LPWORD param_4,UINT param_5,LCID param_6)

{
  undefined1 *puVar1;
  BOOL BVar2;
  size_t _Size;
  int iVar3;
  WORD local_20 [2];
  undefined1 *local_1c;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_1001a5c8;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffc4;
  iVar3 = DAT_100dedec;
  ExceptionList = &local_14;
  puVar1 = &stack0xffffffc4;
  if (DAT_100dedec == 0) {
    ExceptionList = &local_14;
    BVar2 = GetStringTypeW(1,L"",1,local_20);
    iVar3 = 1;
    puVar1 = local_1c;
    if (BVar2 == 0) {
      BVar2 = GetStringTypeA(0,1,"",1,local_20);
      if (BVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      iVar3 = 2;
      puVar1 = local_1c;
    }
  }
  local_1c = puVar1;
  DAT_100dedec = iVar3;
  if (DAT_100dedec != 1) {
    if (DAT_100dedec == 2) {
      if (param_5 == 0) {
        param_5 = DAT_100ded70;
      }
      _Size = WideCharToMultiByte(param_5,0x220,param_2,param_3,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0
                                 );
      if (_Size != 0) {
        local_8 = 0;
        FUN_1000c610();
        local_1c = &stack0xffffffc4;
        _memset(&stack0xffffffc4,0,_Size);
        local_8 = 0xffffffff;
        if (&stack0x00000000 != (undefined1 *)0x3c) {
          iVar3 = WideCharToMultiByte(param_5,0x220,param_2,param_3,&stack0xffffffc4,_Size,
                                      (LPCSTR)0x0,(LPBOOL)0x0);
          if (iVar3 != 0) {
            local_8 = 1;
            FUN_1000c610();
            local_8 = 0xffffffff;
            if (&stack0x00000000 != (undefined1 *)0x3c) {
              if (param_6 == 0) {
                param_6 = DAT_100ded60;
              }
              local_1c = &stack0xffffffc4;
              *(short *)(&stack0xffffffc4 + param_3 * 2) = -1;
              local_20[param_3 + -0xf] = 0xffff;
              BVar2 = GetStringTypeA(param_6,param_1,&stack0xffffffc4,_Size,(LPWORD)&stack0xffffffc4
                                    );
              if ((local_20[param_3 + -0xf] != 0xffff) &&
                 (*(short *)(&stack0xffffffc4 + param_3 * 2) == -1)) {
                FUN_1000b840((undefined4 *)param_4,(undefined4 *)&stack0xffffffc4,param_3 * 2);
                ExceptionList = local_14;
                return BVar2;
              }
            }
          }
        }
      }
    }
    ExceptionList = local_14;
    return 0;
  }
  BVar2 = GetStringTypeW(param_1,param_2,param_3,param_4);
  ExceptionList = local_14;
  return BVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100118a8 FUN_100118a8
 * Signature and identifiers may be inferred. Body: 100118a8-100118d4
 * Decompiler message: 
 */

char * __cdecl FUN_100118a8(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    iVar1 = 1;
    param_3 = 10;
  }
  else {
    iVar1 = 0;
  }
  FUN_100118d5(param_1,param_2,param_3,iVar1);
  return param_2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100118d5 FUN_100118d5
 * Signature and identifiers may be inferred. Body: 100118d5-10011930
 * Decompiler message: 
 */

void __cdecl FUN_100118d5(uint param_1,char *param_2,uint param_3,int param_4)

{
  ulonglong uVar1;
  char *pcVar2;
  char *pcVar3;
  char cVar4;
  
  pcVar2 = param_2;
  if (param_4 != 0) {
    *param_2 = '-';
    param_2 = param_2 + 1;
    param_1 = -param_1;
    pcVar2 = param_2;
  }
  do {
    pcVar3 = pcVar2;
    uVar1 = (ulonglong)param_1;
    param_1 = param_1 / param_3;
    cVar4 = (char)(uVar1 % (ulonglong)param_3);
    if ((uint)(uVar1 % (ulonglong)param_3) < 10) {
      cVar4 = cVar4 + '0';
    }
    else {
      cVar4 = cVar4 + 'W';
    }
    *pcVar3 = cVar4;
    pcVar2 = pcVar3 + 1;
  } while (param_1 != 0);
  pcVar3[1] = '\0';
  do {
    cVar4 = *pcVar3;
    *pcVar3 = *param_2;
    *param_2 = cVar4;
    pcVar3 = pcVar3 + -1;
    param_2 = param_2 + 1;
  } while (param_2 < pcVar3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011931 FUN_10011931
 * Signature and identifiers may be inferred. Body: 10011931-1001195a
 * Decompiler message: 
 */

char * __cdecl FUN_10011931(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = 0;
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    iVar1 = 1;
  }
  FUN_100118d5(param_1,param_2,param_3,iVar1);
  return param_2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001195b gap_routine_1001195b
 * Signature and identifiers may be inferred. Body: 1001195b-10011975
 * Decompiler message: 
 */

char * gap_routine_1001195b(uint param_1,char *param_2,uint param_3)

{
  FUN_100118d5(param_1,param_2,param_3,0);
  return param_2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011976 FUN_10011976
 * Signature and identifiers may be inferred. Body: 10011976-100119a6
 * Decompiler message: 
 */

char * __cdecl FUN_10011976(int param_1,int param_2,char *param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = 0;
  if (((param_4 == 10) && (param_2 < 1)) && (param_2 < 0)) {
    iVar1 = 1;
  }
  FUN_100119a7(param_1,param_2,param_3,param_4,iVar1);
  return param_3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100119a7 FUN_100119a7
 * Signature and identifiers may be inferred. Body: 100119a7-10011a2c
 * Decompiler message: 
 */

void FUN_100119a7(int param_1,int param_2,char *param_3,uint param_4,int param_5)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  bool bVar4;
  undefined8 uVar5;
  longlong lVar6;
  uint uVar7;
  
  if (param_5 != 0) {
    *param_3 = '-';
    param_3 = param_3 + 1;
    bVar4 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(param_2 + (uint)bVar4);
  }
  lVar6 = CONCAT44(param_2,param_1);
  pcVar1 = param_3;
  do {
    pcVar3 = pcVar1;
    uVar7 = (uint)((ulonglong)lVar6 >> 0x20);
    uVar5 = __aullrem((uint)lVar6,uVar7,param_4,0);
    lVar6 = __aulldiv((uint)lVar6,uVar7,param_4,0);
    if ((uint)uVar5 < 10) {
      cVar2 = (char)uVar5 + '0';
    }
    else {
      cVar2 = (char)uVar5 + 'W';
    }
    *pcVar3 = cVar2;
    pcVar1 = pcVar3 + 1;
  } while (lVar6 != 0);
  pcVar3[1] = '\0';
  do {
    cVar2 = *pcVar3;
    *pcVar3 = *param_3;
    *param_3 = cVar2;
    pcVar3 = pcVar3 + -1;
    param_3 = param_3 + 1;
  } while (param_3 < pcVar3);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011a2d FUN_10011a2d
 * Signature and identifiers may be inferred. Body: 10011a2d-10011a47
 * Decompiler message: 
 */

char * __cdecl FUN_10011a2d(int param_1,int param_2,char *param_3,uint param_4)

{
  FUN_100119a7(param_1,param_2,param_3,param_4,0);
  return param_3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011a50 FUN_10011a50
 * Signature and identifiers may be inferred. Body: 10011a50-10011b1f
 * Decompiler message: 
 */

uint __thiscall FUN_10011a50(void *this,byte *param_1,byte *param_2)

{
  bool bVar1;
  int iVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  void *extraout_ECX;
  void *this_00;
  void *extraout_ECX_00;
  uint uVar8;
  uint uVar9;
  uint uVar7;
  
  iVar2 = DAT_100deef0;
  if (DAT_100ded60 == 0) {
    bVar5 = 0xff;
    do {
      do {
        cVar6 = '\0';
        if (bVar5 == 0) goto LAB_10011a9e;
        bVar5 = *param_2;
        param_2 = param_2 + 1;
        bVar4 = *param_1;
        param_1 = param_1 + 1;
      } while (bVar4 == bVar5);
      bVar3 = bVar5 + 0xbf + (-((byte)(bVar5 + 0xbf) < 0x1a) & 0x20U) + 0x41;
      bVar4 = bVar4 + 0xbf;
      bVar5 = bVar4 + (-(bVar4 < 0x1a) & 0x20U) + 0x41;
    } while (bVar5 == bVar3);
    cVar6 = (bVar5 < bVar3) * -2 + '\x01';
LAB_10011a9e:
    uVar7 = (uint)cVar6;
  }
  else {
    LOCK();
    DAT_100deef0 = DAT_100deef0 + 1;
    UNLOCK();
    bVar1 = 0 < DAT_100deee0;
    if (bVar1) {
      LOCK();
      UNLOCK();
      DAT_100deef0 = iVar2;
      FUN_10009fed(0x13);
      this = extraout_ECX;
    }
    uVar9 = (uint)bVar1;
    uVar7 = 0xff;
    uVar8 = 0;
    do {
      do {
        if ((char)uVar7 == '\0') goto LAB_10011aff;
        bVar5 = *param_2;
        uVar7 = CONCAT31((int3)(uVar7 >> 8),bVar5);
        param_2 = param_2 + 1;
        bVar4 = *param_1;
        uVar8 = CONCAT31((int3)(uVar8 >> 8),bVar4);
        param_1 = param_1 + 1;
      } while (bVar5 == bVar4);
      uVar8 = FUN_1000b006(this,uVar8);
      uVar7 = FUN_1000b006(this_00,uVar7);
      this = extraout_ECX_00;
    } while ((byte)uVar8 == (byte)uVar7);
    uVar8 = (uint)((byte)uVar8 < (byte)uVar7);
    uVar7 = (1 - uVar8) - (uint)(uVar8 != 0);
LAB_10011aff:
    if (uVar9 == 0) {
      LOCK();
      DAT_100deef0 = DAT_100deef0 + -1;
      UNLOCK();
    }
    else {
      FUN_1000a04e(0x13);
    }
  }
  return uVar7;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011b20 FUN_10011b20
 * Signature and identifiers may be inferred. Body: 10011b20-10011c20
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10011b20(byte *param_1,char *param_2,void *param_3)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  ushort uVar4;
  uint uVar5;
  undefined4 uVar6;
  void *this;
  uint uVar7;
  bool bVar8;
  uint uVar9;
  
  iVar2 = DAT_100deef0;
  uVar6 = 0;
  if (param_3 != (void *)0x0) {
    if (DAT_100ded60 == 0) {
      do {
        bVar3 = *param_1;
        cVar1 = *param_2;
        uVar4 = CONCAT11(bVar3,cVar1);
        if (bVar3 == 0) break;
        uVar4 = CONCAT11(bVar3,cVar1);
        uVar7 = (uint)uVar4;
        if (cVar1 == '\0') break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
        if ((0x40 < bVar3) && (bVar3 < 0x5b)) {
          uVar7 = (uint)CONCAT11(bVar3 + 0x20,cVar1);
        }
        uVar4 = (ushort)uVar7;
        bVar3 = (byte)uVar7;
        if ((0x40 < bVar3) && (bVar3 < 0x5b)) {
          uVar4 = (ushort)CONCAT31((int3)(uVar7 >> 8),bVar3 + 0x20);
        }
        bVar3 = (byte)(uVar4 >> 8);
        bVar8 = bVar3 < (byte)uVar4;
        if (bVar3 != (byte)uVar4) goto LAB_10011b7f;
        param_3 = (void *)((int)param_3 + -1);
      } while (param_3 != (void *)0x0);
      uVar6 = 0;
      bVar3 = (byte)(uVar4 >> 8);
      bVar8 = bVar3 < (byte)uVar4;
      if (bVar3 != (byte)uVar4) {
LAB_10011b7f:
        uVar6 = 0xffffffff;
        if (!bVar8) {
          uVar6 = 1;
        }
      }
    }
    else {
      LOCK();
      DAT_100deef0 = DAT_100deef0 + 1;
      UNLOCK();
      bVar8 = 0 < DAT_100deee0;
      if (bVar8) {
        LOCK();
        UNLOCK();
        DAT_100deef0 = iVar2;
        FUN_10009fed(0x13);
      }
      uVar9 = (uint)bVar8;
      uVar5 = 0;
      uVar7 = 0;
      do {
        uVar5 = CONCAT31((int3)(uVar5 >> 8),*param_1);
        uVar7 = CONCAT31((int3)(uVar7 >> 8),*param_2);
        if ((uVar5 == 0) || (uVar7 == 0)) break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
        uVar7 = FUN_1000b006(param_3,uVar7);
        uVar5 = FUN_1000b006(this,uVar5);
        bVar8 = uVar5 < uVar7;
        if (uVar5 != uVar7) goto LAB_10011bf5;
        param_3 = (void *)((int)param_3 + -1);
      } while (param_3 != (void *)0x0);
      uVar6 = 0;
      bVar8 = uVar5 < uVar7;
      if (uVar5 != uVar7) {
LAB_10011bf5:
        uVar6 = 0xffffffff;
        if (!bVar8) {
          uVar6 = 1;
        }
      }
      if (uVar9 == 0) {
        LOCK();
        DAT_100deef0 = DAT_100deef0 + -1;
        UNLOCK();
      }
      else {
        FUN_1000a04e(0x13);
      }
    }
  }
  return uVar6;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011c21 FUN_10011c21
 * Signature and identifiers may be inferred. Body: 10011c21-10011cab
 * Decompiler message: 
 */

int __thiscall FUN_10011c21(void *this,byte *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  
  while( true ) {
    if (DAT_10020a98 < 2) {
      uVar1 = (byte)PTR_DAT_10020aa4[(uint)*param_1 * 2] & 8;
      this = PTR_DAT_10020aa4;
    }
    else {
      puVar6 = &DAT_00000008;
      uVar1 = FUN_1000af1a(this,(uint)*param_1,8);
      this = puVar6;
    }
    if (uVar1 == 0) break;
    param_1 = param_1 + 1;
  }
  uVar1 = (uint)*param_1;
  pbVar5 = param_1 + 1;
  if ((uVar1 == 0x2d) || (uVar4 = uVar1, uVar1 == 0x2b)) {
    uVar4 = (uint)*pbVar5;
    pbVar5 = param_1 + 2;
  }
  iVar3 = 0;
  while( true ) {
    if (DAT_10020a98 < 2) {
      uVar2 = (byte)PTR_DAT_10020aa4[uVar4 * 2] & 4;
    }
    else {
      puVar6 = (undefined1 *)0x4;
      uVar2 = FUN_1000af1a(this,uVar4,4);
      this = puVar6;
    }
    if (uVar2 == 0) break;
    iVar3 = (uVar4 - 0x30) + iVar3 * 10;
    uVar4 = (uint)*pbVar5;
    pbVar5 = pbVar5 + 1;
  }
  if (uVar1 == 0x2d) {
    iVar3 = -iVar3;
  }
  return iVar3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011cb7 gap_routine_10011cb7
 * Signature and identifiers may be inferred. Body: 10011cb7-10011d70
 * Decompiler message: 
 */

undefined8 __thiscall gap_routine_10011cb7(undefined1 *param_1,byte *param_2)

{
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  byte *pbVar7;
  bool bVar8;
  longlong lVar9;
  undefined1 *puVar10;
  
  while( true ) {
    if (DAT_10020a98 < 2) {
      uVar2 = (byte)PTR_DAT_10020aa4[(uint)*param_2 * 2] & 8;
      param_1 = PTR_DAT_10020aa4;
    }
    else {
      puVar10 = &DAT_00000008;
      uVar2 = FUN_1000af1a(param_1,(uint)*param_2,8);
      param_1 = puVar10;
    }
    if (uVar2 == 0) break;
    param_2 = param_2 + 1;
  }
  uVar2 = (uint)*param_2;
  pbVar7 = param_2 + 1;
  if ((uVar2 == 0x2d) || (uVar6 = uVar2, uVar2 == 0x2b)) {
    uVar6 = (uint)*pbVar7;
    pbVar7 = param_2 + 2;
  }
  iVar5 = 0;
  uVar1 = ZEXT48(param_1);
  while( true ) {
    iVar4 = (int)(uVar1 >> 0x20);
    if (DAT_10020a98 < 2) {
      uVar3 = (byte)PTR_DAT_10020aa4[uVar6 * 2] & 4;
    }
    else {
      uVar3 = FUN_1000af1a((void *)uVar1,uVar6,4);
    }
    if (uVar3 == 0) break;
    lVar9 = gap_routine_10012690(iVar5,iVar4,10,0);
    uVar1 = lVar9 + (int)(uVar6 - 0x30);
    iVar5 = (int)uVar1;
    uVar6 = (uint)*pbVar7;
    pbVar7 = pbVar7 + 1;
  }
  if (uVar2 == 0x2d) {
    bVar8 = iVar5 != 0;
    iVar5 = -iVar5;
    iVar4 = -(iVar4 + (uint)bVar8);
  }
  return CONCAT44(iVar4,iVar5);
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011d71 FUN_10011d71
 * Signature and identifiers may be inferred. Body: 10011d71-10011dcd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10011d71(uint param_1)

{
  undefined4 uVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ec51(param_1);
    uVar1 = FUN_10011dce(param_1);
    FUN_1000ecb0(param_1);
    return uVar1;
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011dce FUN_10011dce
 * Signature and identifiers may be inferred. Body: 10011dce-10011e50
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10011dce(uint param_1)

{
  int iVar1;
  int iVar2;
  HANDLE hObject;
  BOOL BVar3;
  DWORD DVar4;
  undefined4 uVar5;
  
  iVar1 = FUN_1000eb68(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = FUN_1000eb68(2);
      iVar2 = FUN_1000eb68(1);
      if (iVar2 == iVar1) goto LAB_10011e1c;
    }
    hObject = (HANDLE)FUN_1000eb68(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      goto LAB_10011e1e;
    }
  }
LAB_10011e1c:
  DVar4 = 0;
LAB_10011e1e:
  FUN_1000eae9(param_1);
  *(undefined1 *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = 0;
  if (DVar4 == 0) {
    uVar5 = 0;
  }
  else {
    FUN_1000e8c5(DVar4);
    uVar5 = 0xffffffff;
  }
  return uVar5;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011e51 FUN_10011e51
 * Signature and identifiers may be inferred. Body: 10011e51-10011e7b
 * Decompiler message: 
 */

void __cdecl FUN_10011e51(undefined4 *param_1)

{
  if (((param_1[3] & 0x83) != 0) && ((param_1[3] & 8) != 0)) {
    FUN_100073e0((undefined *)param_1[2]);
    *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) & 0xfbf7;
    *param_1 = 0;
    param_1[2] = 0;
    param_1[1] = 0;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011e7c FUN_10011e7c
 * Signature and identifiers may be inferred. Body: 10011e7c-10011ea9
 * Decompiler message: 
 */

void FUN_10011e7c(void)

{
  if (DAT_100deea8 == 0) {
    FUN_10009fed(0xb);
    if (DAT_100deea8 == 0) {
      FUN_10011ec0();
      DAT_100deea8 = DAT_100deea8 + 1;
    }
    FUN_1000a04e(0xb);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011eaa gap_routine_10011eaa
 * Signature and identifiers may be inferred. Body: 10011eaa-10011ebf
 * Decompiler message: 
 */

void gap_routine_10011eaa(void)

{
  FUN_10009fed(0xb);
  FUN_10011ec0();
  FUN_1000a04e(0xb);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011ec0 FUN_10011ec0
 * Signature and identifiers may be inferred. Body: 10011ec0-10012146
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10011ec0(void)

{
  char cVar1;
  char cVar2;
  uint *_Str1;
  DWORD DVar3;
  int iVar4;
  size_t sVar5;
  void *this;
  uint *_Source;
  int local_8;
  
  FUN_10009fed(0xc);
  DAT_10021f70 = 0xffffffff;
  DAT_10021f60 = 0xffffffff;
  DAT_100dedf0 = 0;
  _Str1 = (uint *)FUN_100126e5("TZ");
  if (_Str1 == (uint *)0x0) {
    FUN_1000a04e(0xc);
    DVar3 = GetTimeZoneInformation((LPTIME_ZONE_INFORMATION)&DAT_100dedf8);
    if (DVar3 == 0xffffffff) {
      return;
    }
    DAT_10021ecc = (void *)(DAT_100dedf8 * 0x3c);
    DAT_100dedf0 = 1;
    if (DAT_100dee3e != 0) {
      DAT_10021ecc = (void *)((int)DAT_10021ecc + DAT_100dee4c * 0x3c);
    }
    if ((DAT_100dee92 == 0) || (DAT_100deea0 == 0)) {
      DAT_10021ed0 = 0;
      _DAT_10021ed4 = 0;
    }
    else {
      DAT_10021ed0 = 1;
      _DAT_10021ed4 = (DAT_100deea0 - DAT_100dee4c) * 0x3c;
    }
    iVar4 = WideCharToMultiByte(DAT_100ded70,0x220,(LPCWSTR)&DAT_100dedfc,-1,PTR_DAT_10021f58,0x3f,
                                (LPCSTR)0x0,&local_8);
    if ((iVar4 == 0) || (local_8 != 0)) {
      *PTR_DAT_10021f58 = 0;
    }
    else {
      PTR_DAT_10021f58[0x3f] = 0;
    }
    iVar4 = WideCharToMultiByte(DAT_100ded70,0x220,(LPCWSTR)&DAT_100dee50,-1,PTR_DAT_10021f5c,0x3f,
                                (LPCSTR)0x0,&local_8);
    if ((iVar4 != 0) && (local_8 == 0)) {
      PTR_DAT_10021f5c[0x3f] = 0;
      return;
    }
LAB_10012131:
    *PTR_DAT_10021f5c = 0;
  }
  else {
    if (((char)*_Str1 != '\0') &&
       ((DAT_100deea4 == (uint *)0x0 ||
        (iVar4 = _strcmp((char *)_Str1,(char *)DAT_100deea4), iVar4 != 0)))) {
      FUN_100073e0((undefined *)DAT_100deea4);
      sVar5 = _strlen((char *)_Str1);
      DAT_100deea4 = _malloc(sVar5 + 1);
      if (DAT_100deea4 != (uint *)0x0) {
        FUN_1000b6f0(DAT_100deea4,_Str1);
        FUN_1000a04e(0xc);
        _strncpy(PTR_DAT_10021f58,(char *)_Str1,3);
        _Source = (uint *)((int)_Str1 + 3);
        PTR_DAT_10021f58[3] = 0;
        cVar1 = *(char *)_Source;
        if (cVar1 == '-') {
          _Source = _Str1 + 1;
        }
        iVar4 = FUN_10011c21(this,(byte *)_Source);
        DAT_10021ecc = (void *)(iVar4 * 0xe10);
        for (; (cVar2 = (char)*_Source, cVar2 == '+' || (('/' < cVar2 && (cVar2 < ':'))));
            _Source = (uint *)((int)_Source + 1)) {
        }
        if ((char)*_Source == ':') {
          _Source = (uint *)((int)_Source + 1);
          iVar4 = FUN_10011c21(DAT_10021ecc,(byte *)_Source);
          DAT_10021ecc = (void *)((int)DAT_10021ecc + iVar4 * 0x3c);
          for (; ('/' < (char)*_Source && ((char)*_Source < ':'));
              _Source = (uint *)((int)_Source + 1)) {
          }
          if ((char)*_Source == ':') {
            _Source = (uint *)((int)_Source + 1);
            iVar4 = FUN_10011c21(DAT_10021ecc,(byte *)_Source);
            DAT_10021ecc = (void *)((int)DAT_10021ecc + iVar4);
            for (; ('/' < (char)*_Source && ((char)*_Source < ':'));
                _Source = (uint *)((int)_Source + 1)) {
            }
          }
        }
        if (cVar1 == '-') {
          DAT_10021ecc = (void *)-(int)DAT_10021ecc;
        }
        DAT_10021ed0 = (int)(char)*_Source;
        if (DAT_10021ed0 != 0) {
          _strncpy(PTR_DAT_10021f5c,(char *)_Source,3);
          PTR_DAT_10021f5c[3] = 0;
          return;
        }
        goto LAB_10012131;
      }
    }
    FUN_1000a04e(0xc);
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012147 gap_routine_10012147
 * Signature and identifiers may be inferred. Body: 10012147-10012167
 * Decompiler message: 
 */

bool gap_routine_10012147(int *param_1)

{
  bool bVar1;
  
  FUN_10009fed(0xb);
  bVar1 = FUN_10012168(param_1);
  FUN_1000a04e(0xb);
  return bVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012168 FUN_10012168
 * Signature and identifiers may be inferred. Body: 10012168-10012313
 * Decompiler message: 
 */

bool __cdecl FUN_10012168(int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  if (DAT_10021ed0 != 0) {
    uVar5 = param_1[5];
    if ((uVar5 != DAT_10021f60) || (uVar5 != DAT_10021f70)) {
      if (DAT_100dedf0 == 0) {
        FUN_10012314(1,1,uVar5,4,1,0,0,2,0,0,0);
        FUN_10012314(0,1,param_1[5],10,5,0,0,2,0,0,0);
      }
      else {
        if (DAT_100dee90 != 0) {
          uVar6 = (uint)DAT_100dee96;
          uVar3 = 0;
          uVar4 = 0;
        }
        else {
          uVar3 = (uint)DAT_100dee94;
          uVar6 = 0;
          uVar4 = (uint)DAT_100dee96;
        }
        FUN_10012314(1,(uint)(DAT_100dee90 == 0),uVar5,(uint)DAT_100dee92,uVar4,uVar3,uVar6,
                     (uint)DAT_100dee98,(uint)DAT_100dee9a,(uint)DAT_100dee9c,(uint)DAT_100dee9e);
        if (DAT_100dee3c != 0) {
          uVar6 = (uint)DAT_100dee42;
          uVar3 = 0;
          uVar4 = 0;
          uVar5 = param_1[5];
        }
        else {
          uVar3 = (uint)DAT_100dee40;
          uVar6 = 0;
          uVar4 = (uint)DAT_100dee42;
          uVar5 = param_1[5];
        }
        FUN_10012314(0,(uint)(DAT_100dee3c == 0),uVar5,(uint)DAT_100dee3e,uVar4,uVar3,uVar6,
                     (uint)DAT_100dee44,(uint)DAT_100dee46,(uint)DAT_100dee48,(uint)DAT_100dee4a);
      }
    }
    iVar1 = param_1[7];
    if (DAT_10021f64 < DAT_10021f74) {
      if ((DAT_10021f64 <= iVar1) && (iVar1 <= DAT_10021f74)) {
        if ((DAT_10021f64 < iVar1) && (iVar1 < DAT_10021f74)) {
          return true;
        }
LAB_100122e0:
        iVar2 = ((param_1[2] * 0x3c + param_1[1]) * 0x3c + *param_1) * 1000;
        if (iVar1 == DAT_10021f64) {
          return DAT_10021f68 <= iVar2;
        }
        return iVar2 < DAT_10021f78;
      }
    }
    else {
      if (iVar1 < DAT_10021f74) {
        return true;
      }
      if (DAT_10021f64 < iVar1) {
        return true;
      }
      if ((iVar1 <= DAT_10021f74) || (DAT_10021f64 <= iVar1)) goto LAB_100122e0;
    }
  }
  return false;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012314 FUN_10012314
 * Signature and identifiers may be inferred. Body: 10012314-10012453
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl
FUN_10012314(int param_1,int param_2,uint param_3,int param_4,int param_5,int param_6,int param_7,
            int param_8,int param_9,int param_10,int param_11)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 1) {
    if ((param_3 & 3) == 0) {
      iVar1 = *(int *)(&DAT_10021f7c + param_4 * 4);
    }
    else {
      iVar1 = *(int *)(&DAT_10021fb0 + param_4 * 4);
    }
    iVar2 = (int)(param_3 * 0x16d + -0x63db + iVar1 + 1 + ((int)(param_3 - 1) >> 2)) % 7;
    if (param_6 < iVar2) {
      iVar1 = iVar1 + 1 + (param_5 * 7 - iVar2) + param_6;
    }
    else {
      iVar1 = iVar1 + -6 + (param_5 * 7 - iVar2) + param_6;
    }
    if (param_5 == 5) {
      if ((param_3 & 3) == 0) {
        iVar2 = *(int *)(&DAT_10021f80 + param_4 * 4);
      }
      else {
        iVar2 = *(int *)(&DAT_10021fb4 + param_4 * 4);
      }
      if (iVar2 < iVar1) {
        iVar1 = iVar1 + -7;
      }
    }
  }
  else {
    if ((param_3 & 3) == 0) {
      iVar1 = *(int *)(&DAT_10021f7c + param_4 * 4);
    }
    else {
      iVar1 = *(int *)(&DAT_10021fb0 + param_4 * 4);
    }
    iVar1 = iVar1 + param_7;
  }
  if (param_1 == 1) {
    DAT_10021f60 = param_3;
    DAT_10021f68 = ((param_8 * 0x3c + param_9) * 0x3c + param_10) * 1000 + param_11;
    DAT_10021f64 = iVar1;
  }
  else {
    DAT_10021f78 = ((param_8 * 0x3c + param_9) * 0x3c + _DAT_10021ed4 + param_10) * 1000 + param_11;
    if (DAT_10021f78 < 0) {
      DAT_10021f78 = DAT_10021f78 + 86400000;
      DAT_10021f74 = iVar1 + -1;
    }
    else {
      DAT_10021f74 = iVar1;
      if (86399999 < DAT_10021f78) {
        DAT_10021f78 = DAT_10021f78 + -86400000;
        DAT_10021f74 = iVar1 + 1;
      }
    }
    DAT_10021f70 = param_3;
  }
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012454 FUN_10012454
 * Signature and identifiers may be inferred. Body: 10012454-1001250c;10012518-10012566
 * Decompiler message: 
 */

int __cdecl FUN_10012454(LCID param_1,LCTYPE param_2,LPWSTR param_3,int param_4,UINT param_5)

{
  int iVar1;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_1001a628;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (DAT_100deeac == 0) {
    ExceptionList = &local_14;
    iVar1 = GetLocaleInfoW(0,1,(LPWSTR)0x0,0);
    if (iVar1 == 0) {
      iVar1 = GetLocaleInfoA(0,1,(LPSTR)0x0,0);
      if (iVar1 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_100deeac = 2;
    }
    else {
      DAT_100deeac = 1;
    }
  }
  if (DAT_100deeac != 1) {
    if (DAT_100deeac == 2) {
      if (param_5 == 0) {
        param_5 = DAT_100ded70;
      }
      iVar1 = GetLocaleInfoA(param_1,param_2,(LPSTR)0x0,0);
      if (iVar1 != 0) {
        local_8 = 0;
        FUN_1000c610();
        local_8 = 0xffffffff;
        if ((&stack0x00000000 != (undefined1 *)0x34) &&
           (iVar1 = GetLocaleInfoA(param_1,param_2,&stack0xffffffcc,iVar1), iVar1 != 0)) {
          if (param_4 == 0) {
            param_4 = 0;
            param_3 = (LPWSTR)0x0;
          }
          iVar1 = MultiByteToWideChar(param_5,1,&stack0xffffffcc,-1,param_3,param_4);
          ExceptionList = local_14;
          return iVar1;
        }
      }
    }
    ExceptionList = local_14;
    return 0;
  }
  iVar1 = GetLocaleInfoW(param_1,param_2,param_3,param_4);
  ExceptionList = local_14;
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012567 FUN_10012567
 * Signature and identifiers may be inferred. Body: 10012567-10012625;10012631-10012684
 * Decompiler message: 
 */

int __cdecl FUN_10012567(LCID param_1,LCTYPE param_2,LPSTR param_3,int param_4,UINT param_5)

{
  int iVar1;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_1001a638;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (DAT_100deeb0 == 0) {
    ExceptionList = &local_14;
    iVar1 = GetLocaleInfoW(0,1,(LPWSTR)0x0,0);
    if (iVar1 == 0) {
      iVar1 = GetLocaleInfoA(0,1,(LPSTR)0x0,0);
      if (iVar1 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_100deeb0 = 2;
    }
    else {
      DAT_100deeb0 = 1;
    }
  }
  if (DAT_100deeb0 != 2) {
    if (DAT_100deeb0 == 1) {
      if (param_5 == 0) {
        param_5 = DAT_100ded70;
      }
      iVar1 = GetLocaleInfoW(param_1,param_2,(LPWSTR)0x0,0);
      if (iVar1 != 0) {
        local_8 = 0;
        FUN_1000c610();
        local_8 = 0xffffffff;
        if ((&stack0x00000000 != (undefined1 *)0x34) &&
           (iVar1 = GetLocaleInfoW(param_1,param_2,(LPWSTR)&stack0xffffffcc,iVar1), iVar1 != 0)) {
          if (param_4 == 0) {
            param_4 = 0;
            param_3 = (LPSTR)0x0;
          }
          iVar1 = WideCharToMultiByte(param_5,0x220,(LPCWSTR)&stack0xffffffcc,-1,param_3,param_4,
                                      (LPCSTR)0x0,(LPBOOL)0x0);
          ExceptionList = local_14;
          return iVar1;
        }
      }
    }
    ExceptionList = local_14;
    return 0;
  }
  iVar1 = GetLocaleInfoA(param_1,param_2,param_3,param_4);
  ExceptionList = local_14;
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012690 gap_routine_10012690
 * Signature and identifiers may be inferred. Body: 10012690-100126c3
 * Decompiler message: 
 */

longlong gap_routine_10012690(uint param_1,int param_2,uint param_3,int param_4)

{
  if (param_4 == 0 && param_2 == 0) {
    return (ulonglong)param_1 * (ulonglong)param_3;
  }
  return CONCAT44((int)((ulonglong)param_1 * (ulonglong)param_3 >> 0x20) +
                  param_2 * param_3 + param_1 * param_4,
                  (int)((ulonglong)param_1 * (ulonglong)param_3));
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100126e5 FUN_100126e5
 * Signature and identifiers may be inferred. Body: 100126e5-10012761
 * Decompiler message: 
 */

int __cdecl FUN_100126e5(uchar *param_1)

{
  int iVar1;
  size_t _MaxCount;
  size_t sVar2;
  int *piVar3;
  
  if (((DAT_100e0640 != 0) &&
      ((DAT_100debf0 != (int *)0x0 ||
       (((DAT_100debf8 != 0 && (iVar1 = FUN_100127a1(), iVar1 == 0)) && (DAT_100debf0 != (int *)0x0)
        ))))) && (piVar3 = DAT_100debf0, param_1 != (uchar *)0x0)) {
    _MaxCount = _strlen((char *)param_1);
    for (; (char *)*piVar3 != (char *)0x0; piVar3 = piVar3 + 1) {
      sVar2 = _strlen((char *)*piVar3);
      if (((_MaxCount < sVar2) && (((uchar *)*piVar3)[_MaxCount] == '=')) &&
         (iVar1 = __mbsnbicoll((uchar *)*piVar3,param_1,_MaxCount), iVar1 == 0)) {
        return *piVar3 + 1 + _MaxCount;
      }
    }
  }
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012762 __mbsnbicoll
 * Signature and identifiers may be inferred. Body: 10012762-100127a0
 * Decompiler message: 
 */

/* Library Function - Single Match
    __mbsnbicoll
   
   Library: Visual Studio 2003 Release */

int __cdecl __mbsnbicoll(uchar *_Str1,uchar *_Str2,size_t _MaxCount)

{
  int iVar1;
  
  if (_MaxCount == 0) {
    return 0;
  }
  iVar1 = FUN_1001280f(DAT_100df184,1,_Str1,_MaxCount,_Str2,_MaxCount,DAT_100deef4);
  if (iVar1 == 0) {
    return 0x7fffffff;
  }
  return iVar1 + -2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100127a1 FUN_100127a1
 * Signature and identifiers may be inferred. Body: 100127a1-1001280e
 * Decompiler message: 
 */

undefined4 FUN_100127a1(void)

{
  LPCWSTR lpWideCharStr;
  size_t _Size;
  uint *lpMultiByteStr;
  int iVar1;
  undefined4 *puVar2;
  
  lpWideCharStr = (LPCWSTR)*DAT_100debf8;
  puVar2 = DAT_100debf8;
  while( true ) {
    if (lpWideCharStr == (LPCWSTR)0x0) {
      return 0;
    }
    _Size = WideCharToMultiByte(1,0,lpWideCharStr,-1,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
    if (((_Size == 0) || (lpMultiByteStr = _malloc(_Size), lpMultiByteStr == (uint *)0x0)) ||
       (iVar1 = WideCharToMultiByte(1,0,(LPCWSTR)*puVar2,-1,(LPSTR)lpMultiByteStr,_Size,(LPCSTR)0x0,
                                    (LPBOOL)0x0), iVar1 == 0)) break;
    FUN_10012ab7(lpMultiByteStr,0);
    lpWideCharStr = (LPCWSTR)puVar2[1];
    puVar2 = puVar2 + 1;
  }
  return 0xffffffff;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001280f FUN_1001280f
 * Signature and identifiers may be inferred. Body: 1001280f-100129c5;100129dc-10012a34;10012a47-10012a8b
 * Decompiler message: 
 */

int __cdecl
FUN_1001280f(LCID param_1,DWORD param_2,byte *param_3,int param_4,byte *param_5,int param_6,
            UINT param_7)

{
  undefined1 *puVar1;
  int iVar2;
  BOOL BVar3;
  BYTE *pBVar4;
  int iVar5;
  _cpinfo local_40;
  undefined1 *local_2c;
  PCNZWCH local_28;
  int local_24;
  int local_20;
  undefined1 *local_1c;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_1001a648;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffb0;
  ExceptionList = &local_14;
  puVar1 = &stack0xffffffb0;
  if (DAT_100deeb4 == 0) {
    ExceptionList = &local_14;
    iVar2 = CompareStringW(0,0,L"",1,L"",1);
    if (iVar2 == 0) {
      iVar2 = CompareStringA(0,0,"",1,"",1);
      if (iVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_100deeb4 = 2;
      puVar1 = local_1c;
    }
    else {
      DAT_100deeb4 = 1;
      puVar1 = local_1c;
    }
  }
  local_1c = puVar1;
  if (0 < param_4) {
    param_4 = FUN_10012a8c((char *)param_3,param_4);
  }
  if (0 < param_6) {
    param_6 = FUN_10012a8c((char *)param_5,param_6);
  }
  if (DAT_100deeb4 == 2) {
    iVar2 = CompareStringA(param_1,param_2,(PCNZCH)param_3,param_4,(PCNZCH)param_5,param_6);
    ExceptionList = local_14;
    return iVar2;
  }
  if (DAT_100deeb4 == 1) {
    if (param_7 == 0) {
      param_7 = DAT_100ded70;
    }
    if ((param_4 == 0) || (param_6 == 0)) {
      if (param_4 == param_6) {
        ExceptionList = local_14;
        return 2;
      }
      if (1 < param_6) {
        ExceptionList = local_14;
        return 1;
      }
      if (1 < param_4) {
        ExceptionList = local_14;
        return 3;
      }
      BVar3 = GetCPInfo(param_7,&local_40);
      if (BVar3 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      if (0 < param_4) {
        if (local_40.MaxCharSize < 2) {
          ExceptionList = local_14;
          return 3;
        }
        pBVar4 = local_40.LeadByte;
        while( true ) {
          if (local_40.LeadByte[0] == 0) {
            ExceptionList = local_14;
            return 3;
          }
          if (pBVar4[1] == 0) break;
          if ((*pBVar4 <= *param_3) && (*param_3 <= pBVar4[1])) {
            ExceptionList = local_14;
            return 2;
          }
          pBVar4 = pBVar4 + 2;
          local_40.LeadByte[0] = *pBVar4;
        }
        ExceptionList = local_14;
        return 3;
      }
      if (0 < param_6) {
        if (local_40.MaxCharSize < 2) {
          ExceptionList = local_14;
          return 1;
        }
        pBVar4 = local_40.LeadByte;
        while( true ) {
          if (local_40.LeadByte[0] == 0) {
            ExceptionList = local_14;
            return 1;
          }
          if (pBVar4[1] == 0) break;
          if ((*pBVar4 <= *param_5) && (*param_5 <= pBVar4[1])) {
            ExceptionList = local_14;
            return 2;
          }
          pBVar4 = pBVar4 + 2;
          local_40.LeadByte[0] = *pBVar4;
        }
        ExceptionList = local_14;
        return 1;
      }
    }
    local_20 = MultiByteToWideChar(param_7,9,(LPCSTR)param_3,param_4,(LPWSTR)0x0,0);
    if (local_20 != 0) {
      local_8 = 0;
      FUN_1000c610();
      local_8 = 0xffffffff;
      if ((&stack0x00000000 != (undefined1 *)0x50) &&
         (local_28 = (PCNZWCH)&stack0xffffffb0, local_1c = &stack0xffffffb0,
         iVar2 = MultiByteToWideChar(param_7,1,(LPCSTR)param_3,param_4,(LPWSTR)&stack0xffffffb0,
                                     local_20), iVar2 != 0)) {
        iVar2 = MultiByteToWideChar(param_7,9,(LPCSTR)param_5,param_6,(LPWSTR)0x0,0);
        if (iVar2 != 0) {
          local_8 = 1;
          local_24 = iVar2;
          FUN_1000c610();
          local_8 = 0xffffffff;
          if ((&stack0x00000000 != (undefined1 *)0x50) &&
             (local_2c = &stack0xffffffb0, local_1c = &stack0xffffffb0,
             iVar5 = MultiByteToWideChar(param_7,1,(LPCSTR)param_5,param_6,(LPWSTR)&stack0xffffffb0,
                                         iVar2), iVar5 != 0)) {
            iVar2 = CompareStringW(param_1,param_2,local_28,local_20,(PCNZWCH)&stack0xffffffb0,iVar2
                                  );
            ExceptionList = local_14;
            return iVar2;
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012a8c FUN_10012a8c
 * Signature and identifiers may be inferred. Body: 10012a8c-10012ab6
 * Decompiler message: 
 */

int __cdecl FUN_10012a8c(char *param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = param_2;
  for (pcVar1 = param_1; (iVar2 != 0 && (iVar2 = iVar2 + -1, *pcVar1 != '\0')); pcVar1 = pcVar1 + 1)
  {
  }
  if (*pcVar1 != '\0') {
    return param_2;
  }
  return (int)pcVar1 - (int)param_1;
}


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


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012c3e FUN_10012c3e
 * Signature and identifiers may be inferred. Body: 10012c3e-10012c95
 * Decompiler message: 
 */

int __cdecl FUN_10012c3e(uchar *param_1,size_t param_2)

{
  uchar *_Str2;
  int iVar1;
  int *piVar2;
  
  _Str2 = (uchar *)*DAT_100debf0;
  piVar2 = DAT_100debf0;
  while( true ) {
    if (_Str2 == (uchar *)0x0) {
      return -((int)piVar2 - (int)DAT_100debf0 >> 2);
    }
    iVar1 = __mbsnbicoll(param_1,_Str2,param_2);
    if ((iVar1 == 0) &&
       ((*(char *)(*piVar2 + param_2) == '=' || (*(char *)(*piVar2 + param_2) == '\0')))) break;
    _Str2 = (uchar *)piVar2[1];
    piVar2 = piVar2 + 1;
  }
  return (int)piVar2 - (int)DAT_100debf0 >> 2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012c96 FUN_10012c96
 * Signature and identifiers may be inferred. Body: 10012c96-10012cfc
 * Decompiler message: 
 */

undefined4 * __cdecl FUN_10012c96(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  uint *puVar4;
  int iVar5;
  undefined4 *puVar6;
  
  iVar5 = 0;
  if (param_1 != (int *)0x0) {
    iVar1 = *param_1;
    piVar2 = param_1;
    while (iVar1 != 0) {
      piVar2 = piVar2 + 1;
      iVar5 = iVar5 + 1;
      iVar1 = *piVar2;
    }
    puVar3 = _malloc(iVar5 * 4 + 4);
    if (puVar3 == (undefined4 *)0x0) {
      __amsg_exit(9);
    }
    puVar4 = (uint *)*param_1;
    puVar6 = puVar3;
    while (puVar4 != (uint *)0x0) {
      param_1 = param_1 + 1;
      puVar4 = FUN_100130c3(puVar4);
      *puVar6 = puVar4;
      puVar6 = puVar6 + 1;
      puVar4 = (uint *)*param_1;
    }
    *puVar6 = 0;
    return puVar3;
  }
  return (undefined4 *)0x0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012cfd FUN_10012cfd
 * Signature and identifiers may be inferred. Body: 10012cfd-10012e7f;10012e91-10012fcf;10012fe1-1001302b
 * Decompiler message: 
 */

byte * __cdecl FUN_10012cfd(byte *param_1,uint *param_2)

{
  int iVar1;
  uint *puVar2;
  byte *pbVar3;
  int local_3c;
  uint *local_38;
  byte *local_34;
  int *local_30;
  uint *local_2c;
  byte *local_28;
  uint *local_24;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_1001a660;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  pbVar3 = (byte *)0x0;
  if (param_1 == (byte *)0x0) {
    ExceptionList = &local_14;
    pbVar3 = _malloc((size_t)param_2);
  }
  else {
    if (param_2 == (uint *)0x0) {
      ExceptionList = &local_14;
      FUN_100073e0(param_1);
    }
    else {
      ExceptionList = &local_14;
      if (DAT_100e069c == 3) {
        do {
          local_28 = (byte *)0x0;
          if (param_2 < (uint *)0xffffffe1) {
            FUN_10009fed(9);
            local_8 = 0;
            local_2c = (uint *)FUN_1000880c((int)param_1);
            if (local_2c != (uint *)0x0) {
              if (param_2 <= DAT_100e0688) {
                iVar1 = FUN_10009015(local_2c,(int)param_1,(int)param_2);
                if (iVar1 == 0) {
                  local_28 = (byte *)FUN_10008b60(param_2);
                  if (local_28 != (byte *)0x0) {
                    local_24 = (uint *)(*(int *)(param_1 + -4) - 1);
                    puVar2 = local_24;
                    if (param_2 <= local_24) {
                      puVar2 = param_2;
                    }
                    FUN_1000cd00((undefined4 *)local_28,(undefined4 *)param_1,(uint)puVar2);
                    local_2c = (uint *)FUN_1000880c((int)param_1);
                    FUN_10008837(local_2c,(int)param_1);
                  }
                }
                else {
                  local_28 = param_1;
                }
              }
              if (local_28 == (byte *)0x0) {
                if (param_2 == (uint *)0x0) {
                  param_2 = (uint *)0x1;
                }
                param_2 = (uint *)((int)param_2 + 0xfU & 0xfffffff0);
                local_28 = HeapAlloc(DAT_100e068c,0,(SIZE_T)param_2);
                if (local_28 != (byte *)0x0) {
                  local_24 = (uint *)(*(int *)(param_1 + -4) - 1);
                  puVar2 = local_24;
                  if (param_2 <= local_24) {
                    puVar2 = param_2;
                  }
                  FUN_1000cd00((undefined4 *)local_28,(undefined4 *)param_1,(uint)puVar2);
                  FUN_10008837(local_2c,(int)param_1);
                }
              }
            }
            local_8 = 0xffffffff;
            FUN_10012e88();
            if (local_2c == (uint *)0x0) {
              if (param_2 == (uint *)0x0) {
                param_2 = (uint *)0x1;
              }
              param_2 = (uint *)((int)param_2 + 0xfU & 0xfffffff0);
              local_28 = HeapReAlloc(DAT_100e068c,0,param_1,(SIZE_T)param_2);
            }
          }
          if (local_28 != (byte *)0x0) {
            ExceptionList = local_14;
            return local_28;
          }
          if (DAT_100deb60 == (byte *)0x0) {
            ExceptionList = local_14;
            return (byte *)0x0;
          }
          iVar1 = FUN_1000845d(param_2);
        } while (iVar1 != 0);
      }
      else {
        ExceptionList = &local_14;
        if (DAT_100e069c == 2) {
          ExceptionList = &local_14;
          if (param_2 < (uint *)0xffffffe1) {
            if (param_2 == (uint *)0x0) {
              param_2 = (uint *)0x10;
              ExceptionList = &local_14;
            }
            else {
              param_2 = (uint *)((int)param_2 + 0xfU & 0xfffffff0);
              ExceptionList = &local_14;
            }
          }
          do {
            local_28 = pbVar3;
            if (param_2 < (uint *)0xffffffe1) {
              FUN_10009fed(9);
              local_8 = 1;
              pbVar3 = (byte *)FUN_10009989(param_1,&local_3c,(uint *)&local_30);
              local_34 = pbVar3;
              if (pbVar3 == (byte *)0x0) {
                local_28 = HeapReAlloc(DAT_100e068c,0,param_1,(SIZE_T)param_2);
              }
              else {
                if (param_2 < DAT_10020904) {
                  iVar1 = FUN_10009d51(local_3c,local_30,pbVar3,(uint)param_2 >> 4);
                  if (iVar1 == 0) {
                    local_28 = (byte *)FUN_10009a25((uint)param_2 >> 4);
                    if (local_28 != (byte *)0x0) {
                      local_38 = (uint *)((uint)*pbVar3 << 4);
                      puVar2 = local_38;
                      if (param_2 <= local_38) {
                        puVar2 = param_2;
                      }
                      FUN_1000cd00((undefined4 *)local_28,(undefined4 *)param_1,(uint)puVar2);
                      FUN_100099e0(local_3c,(int)local_30,pbVar3);
                    }
                  }
                  else {
                    local_28 = param_1;
                  }
                }
                if ((local_28 == (byte *)0x0) &&
                   (local_28 = HeapAlloc(DAT_100e068c,0,(SIZE_T)param_2), local_28 != (byte *)0x0))
                {
                  local_38 = (uint *)((uint)*pbVar3 << 4);
                  puVar2 = local_38;
                  if (param_2 <= local_38) {
                    puVar2 = param_2;
                  }
                  FUN_1000cd00((undefined4 *)local_28,(undefined4 *)param_1,(uint)puVar2);
                  FUN_100099e0(local_3c,(int)local_30,pbVar3);
                }
              }
              local_8 = 0xffffffff;
              FUN_10012fd6();
            }
            if (local_28 != pbVar3) {
              ExceptionList = local_14;
              return local_28;
            }
            if (DAT_100deb60 == pbVar3) {
              ExceptionList = local_14;
              return local_28;
            }
            iVar1 = FUN_1000845d(param_2);
          } while (iVar1 != 0);
        }
        else {
          do {
            pbVar3 = (byte *)0x0;
            if (param_2 < (uint *)0xffffffe1) {
              if (param_2 == (uint *)0x0) {
                param_2 = (uint *)0x1;
              }
              param_2 = (uint *)((int)param_2 + 0xfU & 0xfffffff0);
              pbVar3 = HeapReAlloc(DAT_100e068c,0,param_1,(SIZE_T)param_2);
            }
            if (pbVar3 != (byte *)0x0) {
              ExceptionList = local_14;
              return pbVar3;
            }
            if (DAT_100deb60 == (byte *)0x0) {
              ExceptionList = local_14;
              return (byte *)0x0;
            }
            iVar1 = FUN_1000845d(param_2);
          } while (iVar1 != 0);
        }
      }
    }
    pbVar3 = (byte *)0x0;
  }
  ExceptionList = local_14;
  return pbVar3;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012e88 FUN_10012e88
 * Signature and identifiers may be inferred. Body: 10012e88-10012e90
 * Decompiler message: 
 */

void FUN_10012e88(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012fd6 FUN_10012fd6
 * Signature and identifiers may be inferred. Body: 10012fd6-10012fe0
 * Decompiler message: 
 */

void FUN_10012fd6(void)

{
  FUN_1000a04e(9);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001302c FUN_1001302c
 * Signature and identifiers may be inferred. Body: 1001302c-100130c2
 * Decompiler message: 
 */

byte * __cdecl FUN_1001302c(byte *param_1,uint param_2)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  
  if (DAT_100def7c == 0) {
    pbVar2 = (byte *)_strchr((char *)param_1,param_2);
  }
  else {
    FUN_10009fed(0x19);
    while( true ) {
      bVar1 = *param_1;
      uVar3 = (uint)bVar1;
      if (bVar1 == 0) break;
      if ((*(byte *)((int)&DAT_100df080 + uVar3 + 1) & 4) == 0) {
        pbVar2 = param_1;
        if (param_2 == uVar3) break;
      }
      else {
        pbVar2 = param_1 + 1;
        if (param_1[1] == 0) {
          FUN_1000a04e(0x19);
          return (byte *)0x0;
        }
        if (param_2 == CONCAT11(bVar1,param_1[1])) {
          FUN_1000a04e(0x19);
          return param_1;
        }
      }
      param_1 = pbVar2 + 1;
    }
    FUN_1000a04e(0x19);
    pbVar2 = (byte *)(~-(uint)(param_2 != uVar3) & (uint)param_1);
  }
  return pbVar2;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100130c3 FUN_100130c3
 * Signature and identifiers may be inferred. Body: 100130c3-100130ed
 * Decompiler message: 
 */

uint * __cdecl FUN_100130c3(uint *param_1)

{
  size_t sVar1;
  uint *puVar2;
  
  if (param_1 != (uint *)0x0) {
    sVar1 = _strlen((char *)param_1);
    puVar2 = _malloc(sVar1 + 1);
    if (puVar2 != (uint *)0x0) {
      puVar2 = FUN_1000b6f0(puVar2,param_1);
      return puVar2;
    }
  }
  return (uint *)0x0;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100130ee KERNEL32.DLL::HeapAlloc
 * Signature and identifiers may be inferred. Body: 100130ee-100130f3
 * Decompiler message: 
 */

LPVOID HeapAlloc(HANDLE hHeap,DWORD dwFlags,SIZE_T dwBytes)

{
  LPVOID pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100130ee. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = HeapAlloc(hHeap,dwFlags,dwBytes);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100130f4 KERNEL32.DLL::HeapFree
 * Signature and identifiers may be inferred. Body: 100130f4-100130f9
 * Decompiler message: 
 */

BOOL HeapFree(HANDLE hHeap,DWORD dwFlags,LPVOID lpMem)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100130f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = HeapFree(hHeap,dwFlags,lpMem);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100130fa KERNEL32.DLL::GetCommandLineA
 * Signature and identifiers may be inferred. Body: 100130fa-100130ff
 * Decompiler message: 
 */

LPSTR GetCommandLineA(void)

{
  LPSTR pCVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100130fa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pCVar1 = GetCommandLineA();
  return pCVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013100 KERNEL32.DLL::GetVersion
 * Signature and identifiers may be inferred. Body: 10013100-10013105
 * Decompiler message: 
 */

DWORD GetVersion(void)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013100. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetVersion();
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013106 KERNEL32.DLL::GetProcAddress
 * Signature and identifiers may be inferred. Body: 10013106-1001310b
 * Decompiler message: 
 */

FARPROC GetProcAddress(HMODULE hModule,LPCSTR lpProcName)

{
  FARPROC pFVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013106. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pFVar1 = GetProcAddress(hModule,lpProcName);
  return pFVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001310c KERNEL32.DLL::GetModuleHandleA
 * Signature and identifiers may be inferred. Body: 1001310c-10013111
 * Decompiler message: 
 */

HMODULE GetModuleHandleA(LPCSTR lpModuleName)

{
  HMODULE pHVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001310c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pHVar1 = GetModuleHandleA(lpModuleName);
  return pHVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013112 KERNEL32.DLL::GetModuleFileNameA
 * Signature and identifiers may be inferred. Body: 10013112-10013117
 * Decompiler message: 
 */

DWORD GetModuleFileNameA(HMODULE hModule,LPSTR lpFilename,DWORD nSize)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013112. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetModuleFileNameA(hModule,lpFilename,nSize);
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013118 KERNEL32.DLL::GetEnvironmentVariableA
 * Signature and identifiers may be inferred. Body: 10013118-1001311d
 * Decompiler message: 
 */

DWORD GetEnvironmentVariableA(LPCSTR lpName,LPSTR lpBuffer,DWORD nSize)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013118. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetEnvironmentVariableA(lpName,lpBuffer,nSize);
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001311e KERNEL32.DLL::GetVersionExA
 * Signature and identifiers may be inferred. Body: 1001311e-10013123
 * Decompiler message: 
 */

BOOL GetVersionExA(LPOSVERSIONINFOA lpVersionInformation)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001311e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = GetVersionExA(lpVersionInformation);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013124 KERNEL32.DLL::HeapDestroy
 * Signature and identifiers may be inferred. Body: 10013124-10013129
 * Decompiler message: 
 */

BOOL HeapDestroy(HANDLE hHeap)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013124. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = HeapDestroy(hHeap);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001312a KERNEL32.DLL::HeapCreate
 * Signature and identifiers may be inferred. Body: 1001312a-1001312f
 * Decompiler message: 
 */

HANDLE HeapCreate(DWORD flOptions,SIZE_T dwInitialSize,SIZE_T dwMaximumSize)

{
  HANDLE pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001312a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = HeapCreate(flOptions,dwInitialSize,dwMaximumSize);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013130 KERNEL32.DLL::VirtualFree
 * Signature and identifiers may be inferred. Body: 10013130-10013135
 * Decompiler message: 
 */

BOOL VirtualFree(LPVOID lpAddress,SIZE_T dwSize,DWORD dwFreeType)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013130. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = VirtualFree(lpAddress,dwSize,dwFreeType);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013136 KERNEL32.DLL::VirtualAlloc
 * Signature and identifiers may be inferred. Body: 10013136-1001313b
 * Decompiler message: 
 */

LPVOID VirtualAlloc(LPVOID lpAddress,SIZE_T dwSize,DWORD flAllocationType,DWORD flProtect)

{
  LPVOID pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013136. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = VirtualAlloc(lpAddress,dwSize,flAllocationType,flProtect);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001313c KERNEL32.DLL::HeapReAlloc
 * Signature and identifiers may be inferred. Body: 1001313c-10013141
 * Decompiler message: 
 */

LPVOID HeapReAlloc(HANDLE hHeap,DWORD dwFlags,LPVOID lpMem,SIZE_T dwBytes)

{
  LPVOID pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001313c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = HeapReAlloc(hHeap,dwFlags,lpMem,dwBytes);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013142 KERNEL32.DLL::IsBadWritePtr
 * Signature and identifiers may be inferred. Body: 10013142-10013147
 * Decompiler message: 
 */

BOOL IsBadWritePtr(LPVOID lp,UINT_PTR ucb)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013142. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = IsBadWritePtr(lp,ucb);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013148 KERNEL32.DLL::InitializeCriticalSection
 * Signature and identifiers may be inferred. Body: 10013148-1001314d
 * Decompiler message: 
 */

void InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    /* WARNING: Could not recover jumptable at 0x10013148. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeCriticalSection(lpCriticalSection);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001314e KERNEL32.DLL::DeleteCriticalSection
 * Signature and identifiers may be inferred. Body: 1001314e-10013153
 * Decompiler message: 
 */

void DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    /* WARNING: Could not recover jumptable at 0x1001314e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection(lpCriticalSection);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013154 KERNEL32.DLL::EnterCriticalSection
 * Signature and identifiers may be inferred. Body: 10013154-10013159
 * Decompiler message: 
 */

void EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    /* WARNING: Could not recover jumptable at 0x10013154. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  EnterCriticalSection(lpCriticalSection);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001315a KERNEL32.DLL::LeaveCriticalSection
 * Signature and identifiers may be inferred. Body: 1001315a-1001315f
 * Decompiler message: 
 */

void LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    /* WARNING: Could not recover jumptable at 0x1001315a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection(lpCriticalSection);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013160 KERNEL32.DLL::ExitProcess
 * Signature and identifiers may be inferred. Body: 10013160-10013165
 * Decompiler message: 
 */

void ExitProcess(UINT uExitCode)

{
                    /* WARNING: Could not recover jumptable at 0x10013160. Too many branches */
                    /* WARNING: Subroutine does not return */
                    /* WARNING: Treating indirect jump as call */
  ExitProcess(uExitCode);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013166 KERNEL32.DLL::FatalAppExitA
 * Signature and identifiers may be inferred. Body: 10013166-1001316b
 * Decompiler message: 
 */

void FatalAppExitA(UINT uAction,LPCSTR lpMessageText)

{
                    /* WARNING: Could not recover jumptable at 0x10013166. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  FatalAppExitA(uAction,lpMessageText);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001316c KERNEL32.DLL::RtlUnwind
 * Signature and identifiers may be inferred. Body: 1001316c-10013171
 * Decompiler message: 
 */

void RtlUnwind(PVOID TargetFrame,PVOID TargetIp,PEXCEPTION_RECORD ExceptionRecord,PVOID ReturnValue)

{
                    /* WARNING: Could not recover jumptable at 0x1001316c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  RtlUnwind(TargetFrame,TargetIp,ExceptionRecord,ReturnValue);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013172 KERNEL32.DLL::TerminateProcess
 * Signature and identifiers may be inferred. Body: 10013172-10013177
 * Decompiler message: 
 */

BOOL TerminateProcess(HANDLE hProcess,UINT uExitCode)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013172. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = TerminateProcess(hProcess,uExitCode);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013178 KERNEL32.DLL::GetCurrentProcess
 * Signature and identifiers may be inferred. Body: 10013178-1001317d
 * Decompiler message: 
 */

HANDLE GetCurrentProcess(void)

{
  HANDLE pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013178. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = GetCurrentProcess();
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001317e KERNEL32.DLL::GetCurrentThreadId
 * Signature and identifiers may be inferred. Body: 1001317e-10013183
 * Decompiler message: 
 */

DWORD GetCurrentThreadId(void)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001317e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetCurrentThreadId();
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013184 KERNEL32.DLL::TlsSetValue
 * Signature and identifiers may be inferred. Body: 10013184-10013189
 * Decompiler message: 
 */

BOOL TlsSetValue(DWORD dwTlsIndex,LPVOID lpTlsValue)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013184. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = TlsSetValue(dwTlsIndex,lpTlsValue);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001318a KERNEL32.DLL::TlsAlloc
 * Signature and identifiers may be inferred. Body: 1001318a-1001318f
 * Decompiler message: 
 */

DWORD TlsAlloc(void)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001318a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = TlsAlloc();
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013190 KERNEL32.DLL::TlsFree
 * Signature and identifiers may be inferred. Body: 10013190-10013195
 * Decompiler message: 
 */

BOOL TlsFree(DWORD dwTlsIndex)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013190. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = TlsFree(dwTlsIndex);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013196 KERNEL32.DLL::SetLastError
 * Signature and identifiers may be inferred. Body: 10013196-1001319b
 * Decompiler message: 
 */

void SetLastError(DWORD dwErrCode)

{
                    /* WARNING: Could not recover jumptable at 0x10013196. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetLastError(dwErrCode);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001319c KERNEL32.DLL::TlsGetValue
 * Signature and identifiers may be inferred. Body: 1001319c-100131a1
 * Decompiler message: 
 */

LPVOID TlsGetValue(DWORD dwTlsIndex)

{
  LPVOID pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001319c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = TlsGetValue(dwTlsIndex);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131a2 KERNEL32.DLL::GetLastError
 * Signature and identifiers may be inferred. Body: 100131a2-100131a7
 * Decompiler message: 
 */

DWORD GetLastError(void)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131a2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetLastError();
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131a8 KERNEL32.DLL::GetCurrentThread
 * Signature and identifiers may be inferred. Body: 100131a8-100131ad
 * Decompiler message: 
 */

HANDLE GetCurrentThread(void)

{
  HANDLE pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = GetCurrentThread();
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131ae KERNEL32.DLL::SetHandleCount
 * Signature and identifiers may be inferred. Body: 100131ae-100131b3
 * Decompiler message: 
 */

UINT SetHandleCount(UINT uNumber)

{
  UINT UVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131ae. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  UVar1 = SetHandleCount(uNumber);
  return UVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131b4 KERNEL32.DLL::GetStdHandle
 * Signature and identifiers may be inferred. Body: 100131b4-100131b9
 * Decompiler message: 
 */

HANDLE GetStdHandle(DWORD nStdHandle)

{
  HANDLE pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = GetStdHandle(nStdHandle);
  return pvVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131ba KERNEL32.DLL::GetFileType
 * Signature and identifiers may be inferred. Body: 100131ba-100131bf
 * Decompiler message: 
 */

DWORD GetFileType(HANDLE hFile)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131ba. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetFileType(hFile);
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131c0 KERNEL32.DLL::GetStartupInfoA
 * Signature and identifiers may be inferred. Body: 100131c0-100131c5
 * Decompiler message: 
 */

void GetStartupInfoA(LPSTARTUPINFOA lpStartupInfo)

{
                    /* WARNING: Could not recover jumptable at 0x100131c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  GetStartupInfoA(lpStartupInfo);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131c6 KERNEL32.DLL::FreeEnvironmentStringsA
 * Signature and identifiers may be inferred. Body: 100131c6-100131cb
 * Decompiler message: 
 */

BOOL FreeEnvironmentStringsA(LPCH param_1)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131c6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = FreeEnvironmentStringsA(param_1);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131cc KERNEL32.DLL::FreeEnvironmentStringsW
 * Signature and identifiers may be inferred. Body: 100131cc-100131d1
 * Decompiler message: 
 */

BOOL FreeEnvironmentStringsW(LPWCH param_1)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = FreeEnvironmentStringsW(param_1);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131d2 KERNEL32.DLL::WideCharToMultiByte
 * Signature and identifiers may be inferred. Body: 100131d2-100131d7
 * Decompiler message: 
 */

int WideCharToMultiByte(UINT CodePage,DWORD dwFlags,LPCWSTR lpWideCharStr,int cchWideChar,
                       LPSTR lpMultiByteStr,int cbMultiByte,LPCSTR lpDefaultChar,
                       LPBOOL lpUsedDefaultChar)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131d2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = WideCharToMultiByte(CodePage,dwFlags,lpWideCharStr,cchWideChar,lpMultiByteStr,cbMultiByte,
                              lpDefaultChar,lpUsedDefaultChar);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131d8 KERNEL32.DLL::GetEnvironmentStrings
 * Signature and identifiers may be inferred. Body: 100131d8-100131dd
 * Decompiler message: 
 */

LPCH GetEnvironmentStrings(void)

{
  LPCH pCVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pCVar1 = GetEnvironmentStrings();
  return pCVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131de KERNEL32.DLL::GetEnvironmentStringsW
 * Signature and identifiers may be inferred. Body: 100131de-100131e3
 * Decompiler message: 
 */

LPWCH GetEnvironmentStringsW(void)

{
  LPWCH pWVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pWVar1 = GetEnvironmentStringsW();
  return pWVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131e4 KERNEL32.DLL::WriteFile
 * Signature and identifiers may be inferred. Body: 100131e4-100131e9
 * Decompiler message: 
 */

BOOL WriteFile(HANDLE hFile,LPCVOID lpBuffer,DWORD nNumberOfBytesToWrite,
              LPDWORD lpNumberOfBytesWritten,LPOVERLAPPED lpOverlapped)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = WriteFile(hFile,lpBuffer,nNumberOfBytesToWrite,lpNumberOfBytesWritten,lpOverlapped);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131ea KERNEL32.DLL::InterlockedDecrement
 * Signature and identifiers may be inferred. Body: 100131ea-100131ef
 * Decompiler message: 
 */

LONG InterlockedDecrement(LONG *lpAddend)

{
  LONG LVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131ea. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LVar1 = InterlockedDecrement(lpAddend);
  return LVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131f0 KERNEL32.DLL::InterlockedIncrement
 * Signature and identifiers may be inferred. Body: 100131f0-100131f5
 * Decompiler message: 
 */

LONG InterlockedIncrement(LONG *lpAddend)

{
  LONG LVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LVar1 = InterlockedIncrement(lpAddend);
  return LVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131f6 KERNEL32.DLL::SetFilePointer
 * Signature and identifiers may be inferred. Body: 100131f6-100131fb
 * Decompiler message: 
 */

DWORD SetFilePointer(HANDLE hFile,LONG lDistanceToMove,PLONG lpDistanceToMoveHigh,DWORD dwMoveMethod
                    )

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131f6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = SetFilePointer(hFile,lDistanceToMove,lpDistanceToMoveHigh,dwMoveMethod);
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100131fc KERNEL32.DLL::UnhandledExceptionFilter
 * Signature and identifiers may be inferred. Body: 100131fc-10013201
 * Decompiler message: 
 */

LONG UnhandledExceptionFilter(_EXCEPTION_POINTERS *ExceptionInfo)

{
  LONG LVar1;
  
                    /* WARNING: Could not recover jumptable at 0x100131fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LVar1 = UnhandledExceptionFilter(ExceptionInfo);
  return LVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013202 KERNEL32.DLL::GetCPInfo
 * Signature and identifiers may be inferred. Body: 10013202-10013207
 * Decompiler message: 
 */

BOOL GetCPInfo(UINT CodePage,LPCPINFO lpCPInfo)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013202. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = GetCPInfo(CodePage,lpCPInfo);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013208 KERNEL32.DLL::GetACP
 * Signature and identifiers may be inferred. Body: 10013208-1001320d
 * Decompiler message: 
 */

void GetACP(void)

{
                    /* WARNING: Could not recover jumptable at 0x10013208. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  GetACP();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001320e KERNEL32.DLL::GetOEMCP
 * Signature and identifiers may be inferred. Body: 1001320e-10013213
 * Decompiler message: 
 */

void GetOEMCP(void)

{
                    /* WARNING: Could not recover jumptable at 0x1001320e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  GetOEMCP();
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013214 KERNEL32.DLL::LoadLibraryA
 * Signature and identifiers may be inferred. Body: 10013214-10013219
 * Decompiler message: 
 */

HMODULE LoadLibraryA(LPCSTR lpLibFileName)

{
  HMODULE pHVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013214. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pHVar1 = LoadLibraryA(lpLibFileName);
  return pHVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001321a KERNEL32.DLL::SetConsoleCtrlHandler
 * Signature and identifiers may be inferred. Body: 1001321a-1001321f
 * Decompiler message: 
 */

BOOL SetConsoleCtrlHandler(PHANDLER_ROUTINE HandlerRoutine,BOOL Add)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001321a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = SetConsoleCtrlHandler(HandlerRoutine,Add);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013220 KERNEL32.DLL::MultiByteToWideChar
 * Signature and identifiers may be inferred. Body: 10013220-10013225
 * Decompiler message: 
 */

int MultiByteToWideChar(UINT CodePage,DWORD dwFlags,LPCSTR lpMultiByteStr,int cbMultiByte,
                       LPWSTR lpWideCharStr,int cchWideChar)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013220. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = MultiByteToWideChar(CodePage,dwFlags,lpMultiByteStr,cbMultiByte,lpWideCharStr,cchWideChar)
  ;
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013226 KERNEL32.DLL::GetStringTypeA
 * Signature and identifiers may be inferred. Body: 10013226-1001322b
 * Decompiler message: 
 */

BOOL GetStringTypeA(LCID Locale,DWORD dwInfoType,LPCSTR lpSrcStr,int cchSrc,LPWORD lpCharType)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013226. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = GetStringTypeA(Locale,dwInfoType,lpSrcStr,cchSrc,lpCharType);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001322c KERNEL32.DLL::GetStringTypeW
 * Signature and identifiers may be inferred. Body: 1001322c-10013231
 * Decompiler message: 
 */

BOOL GetStringTypeW(DWORD dwInfoType,LPCWSTR lpSrcStr,int cchSrc,LPWORD lpCharType)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001322c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = GetStringTypeW(dwInfoType,lpSrcStr,cchSrc,lpCharType);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013232 KERNEL32.DLL::Sleep
 * Signature and identifiers may be inferred. Body: 10013232-10013237
 * Decompiler message: 
 */

void Sleep(DWORD dwMilliseconds)

{
                    /* WARNING: Could not recover jumptable at 0x10013232. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  Sleep(dwMilliseconds);
  return;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013238 KERNEL32.DLL::LCMapStringA
 * Signature and identifiers may be inferred. Body: 10013238-1001323d
 * Decompiler message: 
 */

int LCMapStringA(LCID Locale,DWORD dwMapFlags,LPCSTR lpSrcStr,int cchSrc,LPSTR lpDestStr,int cchDest
                )

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013238. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = LCMapStringA(Locale,dwMapFlags,lpSrcStr,cchSrc,lpDestStr,cchDest);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001323e KERNEL32.DLL::LCMapStringW
 * Signature and identifiers may be inferred. Body: 1001323e-10013243
 * Decompiler message: 
 */

int LCMapStringW(LCID Locale,DWORD dwMapFlags,LPCWSTR lpSrcStr,int cchSrc,LPWSTR lpDestStr,
                int cchDest)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001323e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = LCMapStringW(Locale,dwMapFlags,lpSrcStr,cchSrc,lpDestStr,cchDest);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013244 KERNEL32.DLL::SetStdHandle
 * Signature and identifiers may be inferred. Body: 10013244-10013249
 * Decompiler message: 
 */

BOOL SetStdHandle(DWORD nStdHandle,HANDLE hHandle)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013244. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = SetStdHandle(nStdHandle,hHandle);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001324a KERNEL32.DLL::IsValidLocale
 * Signature and identifiers may be inferred. Body: 1001324a-1001324f
 * Decompiler message: 
 */

BOOL IsValidLocale(LCID Locale,DWORD dwFlags)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001324a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = IsValidLocale(Locale,dwFlags);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013250 KERNEL32.DLL::IsValidCodePage
 * Signature and identifiers may be inferred. Body: 10013250-10013255
 * Decompiler message: 
 */

BOOL IsValidCodePage(UINT CodePage)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013250. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = IsValidCodePage(CodePage);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013256 KERNEL32.DLL::GetLocaleInfoA
 * Signature and identifiers may be inferred. Body: 10013256-1001325b
 * Decompiler message: 
 */

int GetLocaleInfoA(LCID Locale,LCTYPE LCType,LPSTR lpLCData,int cchData)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013256. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = GetLocaleInfoA(Locale,LCType,lpLCData,cchData);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001325c KERNEL32.DLL::EnumSystemLocalesA
 * Signature and identifiers may be inferred. Body: 1001325c-10013261
 * Decompiler message: 
 */

BOOL EnumSystemLocalesA(LOCALE_ENUMPROCA lpLocaleEnumProc,DWORD dwFlags)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001325c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = EnumSystemLocalesA(lpLocaleEnumProc,dwFlags);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013262 KERNEL32.DLL::GetUserDefaultLCID
 * Signature and identifiers may be inferred. Body: 10013262-10013267
 * Decompiler message: 
 */

LCID GetUserDefaultLCID(void)

{
  LCID LVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013262. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LVar1 = GetUserDefaultLCID();
  return LVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013268 KERNEL32.DLL::FlushFileBuffers
 * Signature and identifiers may be inferred. Body: 10013268-1001326d
 * Decompiler message: 
 */

BOOL FlushFileBuffers(HANDLE hFile)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013268. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = FlushFileBuffers(hFile);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001326e KERNEL32.DLL::CloseHandle
 * Signature and identifiers may be inferred. Body: 1001326e-10013273
 * Decompiler message: 
 */

BOOL CloseHandle(HANDLE hObject)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001326e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = CloseHandle(hObject);
  return BVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013274 KERNEL32.DLL::GetTimeZoneInformation
 * Signature and identifiers may be inferred. Body: 10013274-10013279
 * Decompiler message: 
 */

DWORD GetTimeZoneInformation(LPTIME_ZONE_INFORMATION lpTimeZoneInformation)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013274. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetTimeZoneInformation(lpTimeZoneInformation);
  return DVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001327a KERNEL32.DLL::GetLocaleInfoW
 * Signature and identifiers may be inferred. Body: 1001327a-1001327f
 * Decompiler message: 
 */

int GetLocaleInfoW(LCID Locale,LCTYPE LCType,LPWSTR lpLCData,int cchData)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001327a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = GetLocaleInfoW(Locale,LCType,lpLCData,cchData);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013280 KERNEL32.DLL::CompareStringA
 * Signature and identifiers may be inferred. Body: 10013280-10013285
 * Decompiler message: 
 */

int CompareStringA(LCID Locale,DWORD dwCmpFlags,PCNZCH lpString1,int cchCount1,PCNZCH lpString2,
                  int cchCount2)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013280. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = CompareStringA(Locale,dwCmpFlags,lpString1,cchCount1,lpString2,cchCount2);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10013286 KERNEL32.DLL::CompareStringW
 * Signature and identifiers may be inferred. Body: 10013286-1001328b
 * Decompiler message: 
 */

int CompareStringW(LCID Locale,DWORD dwCmpFlags,PCNZWCH lpString1,int cchCount1,PCNZWCH lpString2,
                  int cchCount2)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x10013286. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = CompareStringW(Locale,dwCmpFlags,lpString1,cchCount1,lpString2,cchCount2);
  return iVar1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001328c KERNEL32.DLL::SetEnvironmentVariableA
 * Signature and identifiers may be inferred. Body: 1001328c-10013291
 * Decompiler message: 
 */

BOOL SetEnvironmentVariableA(LPCSTR lpName,LPCSTR lpValue)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x1001328c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = SetEnvironmentVariableA(lpName,lpValue);
  return BVar1;
}


