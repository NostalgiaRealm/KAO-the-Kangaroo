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

