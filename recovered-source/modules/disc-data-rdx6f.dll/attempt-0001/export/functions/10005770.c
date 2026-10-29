/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10005770 FUN_10005770
 * Signature and identifiers may be inferred. Body: 10005770-10005ade
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10005770(int param_1,uint param_2)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  
  (&DAT_100de144)[param_1] = param_2;
  switch(param_1) {
  case 0:
    iVar2 = 2 - (uint)(param_2 != 0);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x10,iVar2);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x11,iVar2);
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
    if ((DAT_100de190 == 0) && (param_2 != 0)) {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,(&DAT_10031d34)[param_2 * 0x8d]);
      if (*(int *)(&DAT_10031d40 + param_2 * 0x234) == 1) {
        thunk_FUN_10005690(1);
        DAT_100de17c = DAT_100de17c + 1;
        return;
      }
    }
    else {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,0);
    }
    thunk_FUN_10005690(0);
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
      uVar3 = 1;
      iVar2 = *DAT_100bed48;
      break;
    case 1:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      uVar3 = 2;
      iVar2 = *DAT_100bed48;
      goto LAB_100059d4;
    case 2:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,5);
      uVar3 = 6;
      iVar2 = *DAT_100bed48;
      break;
    case 3:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,1);
      uVar3 = 3;
      iVar2 = *DAT_100bed48;
LAB_100059d4:
      (**(code **)(iVar2 + 0x58))(DAT_100bed48,0x14,uVar3);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,0);
        DAT_100de17c = DAT_100de17c + 1;
        return;
      }
    default:
      goto switchD_10005924_default;
    }
    (**(code **)(iVar2 + 0x58))(DAT_100bed48,0x14,uVar3);
    if (DAT_100de160 != 0) {
      bVar1 = true;
      iVar2 = *DAT_100bed48;
LAB_10005997:
      (**(code **)(iVar2 + 0x58))(DAT_100bed48,0x1c,bVar1);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    }
    break;
  case 7:
    bVar1 = param_2 != 0 && DAT_100de158 != 1;
    iVar2 = *DAT_100bed48;
    goto LAB_10005997;
  case 8:
    if (DAT_10025d2c == 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x2f,param_2);
      _DAT_100de140 = 0.0;
      DAT_100de17c = DAT_100de17c + 1;
      return;
    }
    DAT_100de17c = DAT_100de17c + 1;
    _DAT_100de140 = (float)((float10)param_2 * (float10)1.9073486328125e-06 * (float10)16.0);
    return;
  case 10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,8,param_2 >> 1);
    DAT_100de190 = param_2 & 1;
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
switchD_10005924_default:
  DAT_100de17c = DAT_100de17c + 1;
  return;
}

