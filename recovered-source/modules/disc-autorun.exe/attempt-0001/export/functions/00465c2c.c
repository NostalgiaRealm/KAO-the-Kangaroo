/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00465c2c FUN_00465c2c
 * Signature and identifiers may be inferred. Body: 00465c2c-00465cce;00465cef-00465d12;00465d4b-00465f1f
 * Decompiler message: 
 */

undefined4 FUN_00465c2c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  do {
    if (*(int *)((int)param_1 + 0x192) == 0) {
      if (*(int *)(*(int *)((int)param_1 + 0x1aa) + 0x50) == 0) {
        iVar1 = FUN_00465b90(param_1);
        param_3 = extraout_ECX;
        if (iVar1 == 0) {
          return 0;
        }
      }
      else {
        iVar1 = FUN_00465a7c(param_1);
        param_3 = extraout_ECX_00;
        if (iVar1 == 0) {
          return 0;
        }
      }
    }
    iVar1 = *(int *)((int)param_1 + 0x192);
    if (iVar1 < 0xcd) {
      if (iVar1 < 0xc5) {
        if (iVar1 < 0xc3) {
          if (iVar1 == 0xc2) {
            iVar1 = FUN_004646a8(param_1,1,0);
            if (iVar1 == 0) {
              return 0;
            }
          }
          else {
            if (iVar1 == 1) goto switchD_00465d0c_caseD_d0;
            if (1 < iVar1 - 0xc0U) goto switchD_00465cc8_default;
            iVar1 = FUN_004646a8(param_1,0,0);
            if (iVar1 == 0) {
              return 0;
            }
          }
        }
        else {
          if (iVar1 == 0xc3) goto switchD_00465cc8_caseD_c5;
          if (iVar1 != 0xc4) goto switchD_00465cc8_default;
          iVar1 = FUN_00465358(param_1);
          if (iVar1 == 0) {
            return 0;
          }
        }
      }
      else {
        switch(iVar1) {
        case 0xc5:
        case 0xc6:
        case 199:
        case 200:
        case 0xcb:
switchD_00465cc8_caseD_c5:
          iVar1 = *param_1;
          *(undefined4 *)(iVar1 + 0x14) = 0x3b;
          *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)((int)param_1 + 0x192);
          (**(code **)*param_1)();
          break;
        case 0xc9:
          iVar1 = FUN_004646a8(param_1,0,1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        case 0xca:
          iVar1 = FUN_004646a8(param_1,1,1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        case 0xcc:
          iVar1 = FUN_004651c4(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        default:
switchD_00465cc8_default:
          iVar1 = *param_1;
          *(undefined4 *)(iVar1 + 0x14) = 0x43;
          *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)((int)param_1 + 0x192);
          (**(code **)*param_1)();
        }
      }
    }
    else if (iVar1 < 0xdc) {
      if (iVar1 == 0xdb) {
        iVar1 = FUN_00465678(param_1);
        if (iVar1 == 0) {
          return 0;
        }
      }
      else {
        switch(iVar1) {
        case 0xcd:
        case 0xce:
        case 0xcf:
          goto switchD_00465cc8_caseD_c5;
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
switchD_00465d0c_caseD_d0:
          iVar1 = *param_1;
          *(undefined4 *)(iVar1 + 0x14) = 0x5b;
          *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)((int)param_1 + 0x192);
          (**(code **)(*param_1 + 4))(param_1,1);
          break;
        case 0xd8:
          iVar1 = FUN_00464600(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        case 0xd9:
          *(undefined4 *)(*param_1 + 0x14) = 0x54;
          (**(code **)(*param_1 + 4))(param_1,1);
          *(undefined4 *)((int)param_1 + 0x192) = 0;
          return 2;
        case 0xda:
          iVar1 = FUN_00464a28(param_1);
          if (iVar1 != 0) {
            *(undefined4 *)((int)param_1 + 0x192) = 0;
            return 1;
          }
          return 0;
        default:
          goto switchD_00465cc8_default;
        }
      }
    }
    else if (iVar1 == 0xdc) {
      iVar1 = FUN_004659e8(param_1,0,param_3);
      if (iVar1 == 0) {
        return 0;
      }
    }
    else if (iVar1 == 0xdd) {
      iVar1 = FUN_004658fc(param_1);
      if (iVar1 == 0) {
        return 0;
      }
    }
    else if (iVar1 - 0xe0U < 0x10) {
      iVar1 = (**(code **)(*(int *)((int)param_1 + 0x1aa) + -0x370 +
                          *(int *)((int)param_1 + 0x192) * 4))(param_1);
      if (iVar1 == 0) {
        return 0;
      }
    }
    else {
      if (iVar1 - 0xe0U != 0x1e) goto switchD_00465cc8_default;
      iVar1 = (**(code **)(*(int *)((int)param_1 + 0x1aa) + 0xc))();
      if (iVar1 == 0) {
        return 0;
      }
    }
    param_3 = 0;
    *(undefined4 *)((int)param_1 + 0x192) = 0;
  } while( true );
}

