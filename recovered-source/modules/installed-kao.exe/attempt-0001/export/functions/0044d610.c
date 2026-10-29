/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044d610 FUN_0044d610
 * Signature and identifiers may be inferred. Body: 0044d610-0044dc15
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044d610(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char *_Str1;
  uint uVar6;
  uint uVar7;
  int iVar8;
  char local_400 [1024];
  
  iVar8 = 0;
  iVar2 = FUN_004b4199(param_1,&DAT_004d3658);
  if (iVar2 == 0) {
    thunk_FUN_0042ec60(s_Could_not_open_file___s___004d3638,param_1);
  }
  while (iVar3 = FUN_004b48e2(local_400,0x400,iVar2), iVar3 != 0) {
    while( true ) {
      iVar8 = iVar8 + 1;
      pcVar4 = _strchr(local_400,0x3b);
      if (pcVar4 != (char *)0x0) {
        *pcVar4 = '\0';
      }
      pcVar4 = _strstr(local_400,&DAT_004d3634);
      if (pcVar4 != (char *)0x0) {
        *pcVar4 = '\0';
      }
      pcVar4 = _strchr(local_400,10);
      if (pcVar4 != (char *)0x0) {
        *pcVar4 = '\0';
      }
      pcVar4 = (char *)thunk_FUN_0042ef00(local_400);
      if (*pcVar4 != '\0') break;
      iVar3 = FUN_004b48e2(local_400,0x400,iVar2);
      if (iVar3 == 0) goto LAB_0044dba7;
    }
    pcVar5 = _strchr(pcVar4,0x3d);
    if (pcVar5 == (char *)0x0) {
      thunk_FUN_0042ec60(s__s__i___Invalid_key_value__004d3614,param_1,iVar8);
    }
    *pcVar5 = '\0';
    _Str1 = (char *)thunk_FUN_0042ef00(pcVar4);
    pcVar4 = (char *)thunk_FUN_0042ef00(pcVar5 + 1);
    iVar3 = __strcmpi(_Str1,s_Common_004d360c);
    if (iVar3 == 0) {
      uVar6 = 0xffffffff;
      do {
        pcVar5 = pcVar4;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar5 = pcVar4 + 1;
        cVar1 = *pcVar4;
        pcVar4 = pcVar5;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      pcVar4 = pcVar5 + -uVar6;
      pcVar5 = (char *)&DAT_00559ca0;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
        pcVar4 = pcVar4 + 4;
        pcVar5 = pcVar5 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar5 = *pcVar4;
        pcVar4 = pcVar4 + 1;
        pcVar5 = pcVar5 + 1;
      }
    }
    else {
      iVar3 = __strcmpi(_Str1,s_RInterface_004d35fc);
      if (iVar3 == 0) {
        uVar6 = 0xffffffff;
        do {
          pcVar5 = pcVar4;
          if (uVar6 == 0) break;
          uVar6 = uVar6 - 1;
          pcVar5 = pcVar4 + 1;
          cVar1 = *pcVar4;
          pcVar4 = pcVar5;
        } while (cVar1 != '\0');
        uVar6 = ~uVar6;
        pcVar4 = pcVar5 + -uVar6;
        pcVar5 = (char *)&DAT_0055989c;
        for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
          *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
          pcVar4 = pcVar4 + 4;
          pcVar5 = pcVar5 + 4;
        }
        for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *pcVar5 = *pcVar4;
          pcVar4 = pcVar4 + 1;
          pcVar5 = pcVar5 + 1;
        }
      }
      else {
        iVar3 = __strcmpi(_Str1,&DAT_004d35f4);
        if (iVar3 == 0) {
          uVar6 = 0xffffffff;
          do {
            pcVar5 = pcVar4;
            if (uVar6 == 0) break;
            uVar6 = uVar6 - 1;
            pcVar5 = pcVar4 + 1;
            cVar1 = *pcVar4;
            pcVar4 = pcVar5;
          } while (cVar1 != '\0');
          uVar6 = ~uVar6;
          pcVar4 = pcVar5 + -uVar6;
          pcVar5 = (char *)&DAT_0055a0dc;
          for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
            *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
            pcVar4 = pcVar4 + 4;
            pcVar5 = pcVar5 + 4;
          }
          for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *pcVar5 = *pcVar4;
            pcVar4 = pcVar4 + 1;
            pcVar5 = pcVar5 + 1;
          }
        }
        else {
          iVar3 = __strcmpi(_Str1,s_Language_004d35e8);
          if (iVar3 == 0) {
            uVar6 = 0xffffffff;
            do {
              pcVar5 = pcVar4;
              if (uVar6 == 0) break;
              uVar6 = uVar6 - 1;
              pcVar5 = pcVar4 + 1;
              cVar1 = *pcVar4;
              pcVar4 = pcVar5;
            } while (cVar1 != '\0');
            uVar6 = ~uVar6;
            pcVar4 = pcVar5 + -uVar6;
            pcVar5 = (char *)&DAT_0055a1dc;
            for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
              *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
              pcVar4 = pcVar4 + 4;
              pcVar5 = pcVar5 + 4;
            }
            for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
              *pcVar5 = *pcVar4;
              pcVar4 = pcVar4 + 1;
              pcVar5 = pcVar5 + 1;
            }
          }
          else {
            iVar3 = __strcmpi(_Str1,s_Width_004d35e0);
            if (iVar3 == 0) {
              DAT_004d344c = FUN_004b31fd(pcVar4);
            }
            else {
              iVar3 = __strcmpi(_Str1,s_Height_004d35d8);
              if (iVar3 == 0) {
                DAT_004d3450 = FUN_004b31fd(pcVar4);
              }
              else {
                iVar3 = __strcmpi(_Str1,s_Windowed_004d35cc);
                if (iVar3 == 0) {
                  iVar3 = FUN_004b31fd(pcVar4);
                  DAT_0055a0a0 = (uint)(iVar3 != 0);
                }
                else {
                  iVar3 = __strcmpi(_Str1,&DAT_004d35c8);
                  if (iVar3 == 0) {
                    DAT_004d3454 = FUN_004b31fd(pcVar4);
                  }
                  else {
                    iVar3 = __strcmpi(_Str1,s_RDevice_004d35bc);
                    if (iVar3 == 0) {
                      DAT_0055a0a4 = FUN_004b31fd(pcVar4);
                    }
                    else {
                      iVar3 = __strcmpi(_Str1,s_Setup_004d35b4);
                      if (iVar3 == 0) {
                        DAT_0055a0a8 = FUN_004b31fd(pcVar4);
                      }
                      else {
                        iVar3 = __strcmpi(_Str1,s_Triple_004d35ac);
                        if (iVar3 == 0) {
                          DAT_0055a0ac = FUN_004b31fd(pcVar4);
                        }
                        else {
                          iVar3 = __strcmpi(_Str1,s_CameraRelativeControll_004d3590);
                          if (iVar3 == 0) {
                            DAT_0055a0d8 = FUN_004b31fd(pcVar4);
                          }
                          else {
                            iVar3 = __strcmpi(_Str1,s_SDevice_004d3584);
                            if (iVar3 == 0) {
                              DAT_0055a0b0 = FUN_004b31fd(pcVar4);
                            }
                            else {
                              iVar3 = __strcmpi(_Str1,s_Reverse_004d3578);
                              if (iVar3 == 0) {
                                DAT_0055a0b8 = FUN_004b31fd(pcVar4);
                              }
                              else {
                                iVar3 = __strcmpi(_Str1,s_Stereo_004d3570);
                                if (iVar3 == 0) {
                                  DAT_0055a0b4 = FUN_004b31fd(pcVar4);
                                }
                                else {
                                  iVar3 = __strcmpi(_Str1,&DAT_004d3568);
                                  if (iVar3 == 0) {
                                    DAT_004d345c = FUN_004b31fd(pcVar4);
                                  }
                                  else {
                                    iVar3 = __strcmpi(_Str1,&DAT_004d3564);
                                    if (iVar3 == 0) {
                                      DAT_004d3458 = FUN_004b31fd(pcVar4);
                                    }
                                    else {
                                      iVar3 = __strcmpi(_Str1,s_Resize_004d355c);
                                      if (iVar3 == 0) {
                                        DAT_004d3460 = FUN_004b31fd(pcVar4);
                                      }
                                      else {
                                        iVar3 = __strcmpi(_Str1,s_EnableSoft_004d354c);
                                        if (iVar3 == 0) {
                                          DAT_0055a0bc = FUN_004b31fd(pcVar4);
                                        }
                                        else {
                                          iVar3 = __strcmpi(_Str1,s_ReleaseVersion_004d3538);
                                          if (iVar3 == 0) {
                                            DAT_0055a0c0 = FUN_004b31fd(pcVar4);
                                          }
                                          else {
                                            iVar3 = __strcmpi(_Str1,s_Intro_004d3530);
                                            if (iVar3 == 0) {
                                              DAT_0055a0c4 = FUN_004b31fd(pcVar4);
                                            }
                                            else {
                                              iVar3 = __strcmpi(_Str1,&DAT_004d3528);
                                              if (iVar3 == 0) {
                                                DAT_0055a0c8 = FUN_004b31fd(pcVar4);
                                              }
                                              else {
                                                iVar3 = __strcmpi(_Str1,s_EndScreens_004d3518);
                                                if (iVar3 == 0) {
                                                  DAT_0055a0cc = FUN_004b31fd(pcVar4);
                                                }
                                                else {
                                                  iVar3 = __strcmpi(_Str1,s_LogoLand_004d350c);
                                                  if (iVar3 == 0) {
                                                    DAT_0055a0d0 = FUN_004b31fd(pcVar4);
                                                  }
                                                  else {
                                                    iVar3 = __strcmpi(_Str1,s_DebugText_004d3500);
                                                    if (iVar3 == 0) {
                                                      DAT_004d3464 = FUN_004b31fd(pcVar4);
                                                    }
                                                    else {
                                                      iVar3 = __strcmpi(_Str1,
                                                  s_DisableMouse_004d34f0);
                                                  if (iVar3 == 0) {
                                                    DAT_0055a0d4 = FUN_004b31fd(pcVar4);
                                                  }
                                                  else {
                                                    iVar3 = __strcmpi(_Str1,&DAT_004d34e8);
                                                    if (iVar3 == 0) {
                                                      DAT_004d3468 = FUN_004b31fd(pcVar4);
                                                    }
                                                    else {
                                                      iVar3 = __strcmpi(_Str1,s_CallStack_004d34dc);
                                                      if (iVar3 == 0) {
                                                        _DAT_004d346c = FUN_004b31fd(pcVar4);
                                                      }
                                                      else {
                                                        iVar3 = __strcmpi(_Str1,s_CDAudio_004d34d0);
                                                        if (iVar3 == 0) {
                                                          _DAT_004d3470 = FUN_004b31fd();
                                                        }
                                                        else {
                                                          thunk_FUN_0042ec60(
                                                  s__s__invalid_key___s__w_value___s_004d34a4,
                                                  param_1,_Str1,pcVar4);
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
LAB_0044dba7:
  FUN_004b40cc(iVar2);
  DAT_0055a0d4 = 1;
  DAT_0055a0c0 = 1;
  DAT_0055a0c4 = 1;
  DAT_0055a0c8 = 1;
  DAT_0055a0d0 = 1;
  uVar6 = 0xffffffff;
  pcVar4 = &DAT_00522c90;
  do {
    pcVar5 = pcVar4;
    if (uVar6 == 0) break;
    uVar6 = uVar6 - 1;
    pcVar5 = pcVar4 + 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar5;
  } while (cVar1 != '\0');
  uVar6 = ~uVar6;
  DAT_0055a0a8 = 0;
  DAT_004d3464 = 0;
  pcVar4 = pcVar5 + -uVar6;
  pcVar5 = (char *)&DAT_0055a0dc;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar5 = pcVar5 + 4;
  }
  _DAT_004d346c = 0;
  DAT_0055a0cc = 0;
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *pcVar5 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar5 = pcVar5 + 1;
  }
  return;
}

