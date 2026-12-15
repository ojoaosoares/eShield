/* Auto-generated integer ML models (DT, RF, MLP) for XDP tail calls. */
#ifndef ESHIELD_ML_MODELS_H
#define ESHIELD_ML_MODELS_H

#define ESHIELD_DT_NFEAT 21

struct eshield_nn_scratch {
    __s64 f[21];
    __s64 x[21];
    __s64 h1[32];
    __s64 h2[16];
};

static __always_inline int eshield_dt_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[19] <= 93500LL) {
        if (f[6] <= 268877968000LL) {
            if (f[1] <= 20500LL) {
                if (f[0] <= 20500LL) {
                    if (f[7] <= 246985812LL) {
                        if (f[0] <= 2500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[5] <= 1040000LL) {
                        if (f[1] <= 500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 1146500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (f[18] <= 1088000LL) {
                    if (f[16] <= 73500LL) {
                        if (f[5] <= 72500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[19] <= 90500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            if (f[7] <= 2572811438LL) {
                return 1;
            } else {
                if (f[18] <= 192500LL) {
                    return 1;
                } else {
                    if (f[6] <= 7337934848000LL) {
                        if (f[5] <= 6979000LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (f[18] <= 1024500LL) {
            if (f[17] <= 272500LL) {
                if (f[1] <= 1500LL) {
                    if (f[19] <= 240500LL) {
                        if (f[18] <= 164500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[5] <= 251500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[5] <= 248500LL) {
                        if (f[0] <= 101500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[18] <= 249500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[16] <= 350500LL) {
                    if (f[0] <= 201500LL) {
                        if (f[19] <= 349500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[10] <= 500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[17] <= 395500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[1] <= 110500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            return 0;
        }
    }
}

static __always_inline int eshield_rf_tree_0(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[1] <= 3500LL) {
                if (f[0] <= 20500LL) {
                    if (f[17] <= 169500LL) {
                        if (f[19] <= 8500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 130000LL) {
                                if (f[5] <= 154000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 147500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[18] <= 263500LL) {
                                if (f[0] <= 9000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 2500LL) {
                                if (f[16] <= 294000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 76026LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (f[17] <= 79000LL) {
                    if (f[1] <= 10000LL) {
                        if (f[18] <= 15000LL) {
                            return 1;
                        } else {
                            if (f[5] <= 77500LL) {
                                if (f[19] <= 15500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[1] <= 13500LL) {
                        return 1;
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[19] <= 26500LL) {
                                if (f[0] <= 3500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        } else {
            if (f[1] <= 1500LL) {
                if (f[0] <= 4000LL) {
                    if (f[19] <= 247500LL) {
                        if (f[18] <= 159500LL) {
                            if (f[19] <= 73500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[5] <= 305500LL) {
                        if (f[1] <= 500LL) {
                            if (f[18] <= 304000LL) {
                                if (f[17] <= 165000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 214500LL) {
                                if (f[5] <= 247000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 246500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 394500LL) {
                            return 1;
                        } else {
                            if (f[19] <= 396000LL) {
                                if (f[0] <= 75000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 813500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[0] <= 3500LL) {
                    if (f[18] <= 92500LL) {
                        if (f[1] <= 9000LL) {
                            if (f[17] <= 83500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 2500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 689500LL) {
                                return 1;
                            } else {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[9] <= 500LL) {
                        if (f[1] <= 57500LL) {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 12500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 85000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 727500LL) {
                                if (f[5] <= 250500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 730500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 33500LL) {
                            if (f[17] <= 244500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 4500LL) {
                                if (f[5] <= 256500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 306500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[14] <= 969LL) {
            if (f[8] <= 42500LL) {
                if (f[6] <= 204802296000LL) {
                    if (f[2] <= 9500LL) {
                        if (f[5] <= 6973500LL) {
                            if (f[5] <= 1348000LL) {
                                return 0;
                            } else {
                                if (f[10] <= 500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 2488930LL) {
                                if (f[0] <= 6000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 153920852LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 42500LL) {
                            if (f[9] <= 71500LL) {
                                if (f[7] <= 15624LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[2] <= 78000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[5] <= 6976500LL) {
                        return 0;
                    } else {
                        if (f[7] <= 189955094LL) {
                            if (f[6] <= 204860952000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 203000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 7337934848000LL) {
                                if (f[5] <= 6977500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    }
}


static __always_inline int eshield_rf_tree_1(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[17] <= 1024500LL) {
        if (f[20] <= 500LL) {
            if (f[2] <= 69000LL) {
                if (f[12] <= 1500LL) {
                    if (f[1] <= 500LL) {
                        if (f[18] <= 53500LL) {
                            if (f[9] <= 500LL) {
                                return 0;
                            } else {
                                if (f[5] <= 49000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 305500LL) {
                                if (f[5] <= 304500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 814000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 92500LL) {
                            if (f[0] <= 20000LL) {
                                if (f[5] <= 87500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[16] <= 272500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 319500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[9] <= 3500LL) {
                        if (f[1] <= 4000LL) {
                            if (f[7] <= 0LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                return 0;
            }
        } else {
            if (f[7] <= 201511LL) {
                if (f[17] <= 169500LL) {
                    if (f[16] <= 75550LL) {
                        if (f[18] <= 43500LL) {
                            if (f[9] <= 3500LL) {
                                if (f[7] <= 152981LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[17] <= 112500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[12] <= 12500LL) {
                                return 0;
                            } else {
                                if (f[5] <= 798000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 102000LL) {
                            if (f[0] <= 14000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[5] <= 113500LL) {
                                if (f[16] <= 111500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[9] <= 1500LL) {
                        if (f[5] <= 521500LL) {
                            if (f[5] <= 519000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[18] <= 667500LL) {
                                return 0;
                            } else {
                                if (f[16] <= 671000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 14188438LL) {
                            if (f[7] <= 28965LL) {
                                if (f[9] <= 3500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 6500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[17] <= 170500LL) {
                                if (f[7] <= 158578LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 218500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[17] <= 168500LL) {
                    if (f[17] <= 108500LL) {
                        if (f[12] <= 3500LL) {
                            if (f[0] <= 14000LL) {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[16] <= 58739LL) {
                            return 0;
                        } else {
                            if (f[16] <= 58830LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[18] <= 42500LL) {
                        if (f[3] <= 2500LL) {
                            if (f[7] <= 533843LL) {
                                if (f[5] <= 217500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[7] <= 335387LL) {
                                if (f[9] <= 4500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[5] <= 215500LL) {
                            if (f[6] <= 37479393LL) {
                                if (f[7] <= 344593LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 381865LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[0] <= 14000LL) {
                                if (f[3] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[1] <= 2500LL) {
            if (f[16] <= 1218500LL) {
                if (f[0] <= 28500LL) {
                    return 1;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            if (f[8] <= 42500LL) {
                if (f[16] <= 1162417LL) {
                    if (f[9] <= 1500LL) {
                        if (f[19] <= 55500LL) {
                            return 0;
                        } else {
                            if (f[10] <= 2500LL) {
                                return 0;
                            } else {
                                if (f[6] <= 459399531LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 2500LL) {
                            if (f[17] <= 1294500LL) {
                                return 0;
                            } else {
                                if (f[18] <= 42500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[3] <= 26500LL) {
                                if (f[3] <= 7500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[3] <= 27500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[2] <= 5500LL) {
                        if (f[13] <= 417LL) {
                            if (f[0] <= 8500LL) {
                                if (f[16] <= 1356625LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 4000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[10] <= 1500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 7337934848000LL) {
                            if (f[8] <= 1500LL) {
                                if (f[9] <= 5500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[8] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    }
}


static __always_inline int eshield_rf_tree_2(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[0] <= 20500LL) {
        if (f[3] <= 1500LL) {
            if (f[17] <= 1031500LL) {
                if (f[18] <= 127500LL) {
                    if (f[17] <= 112500LL) {
                        if (f[16] <= 88500LL) {
                            if (f[0] <= 9500LL) {
                                if (f[19] <= 26000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 92500LL) {
                                if (f[19] <= 91500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 23500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 119500LL) {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 3500LL) {
                        if (f[18] <= 869000LL) {
                            if (f[0] <= 7500LL) {
                                if (f[17] <= 242500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 1012500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[0] <= 8500LL) {
                            if (f[0] <= 6500LL) {
                                if (f[1] <= 23500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 728500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[0] <= 19500LL) {
                                return 1;
                            } else {
                                if (f[17] <= 351000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[20] <= 500LL) {
                    return 0;
                } else {
                    if (f[0] <= 19500LL) {
                        if (f[13] <= 500LL) {
                            if (f[5] <= 1348000LL) {
                                return 0;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 17500LL) {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[19] <= 68500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        } else {
            if (f[1] <= 2500LL) {
                if (f[16] <= 56000LL) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (f[6] <= 273415456000LL) {
                    if (f[5] <= 62026500LL) {
                        if (f[7] <= 149133758LL) {
                            if (f[12] <= 2500LL) {
                                if (f[6] <= 9300252LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 115907LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[18] <= 208500LL) {
                                if (f[18] <= 203500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 20183LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[7] <= 2572578812LL) {
                        return 1;
                    } else {
                        if (f[3] <= 5000LL) {
                            return 0;
                        } else {
                            if (f[6] <= 7338983424000LL) {
                                if (f[7] <= 5662310500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[18] <= 1024500LL) {
            if (f[10] <= 500LL) {
                if (f[5] <= 272500LL) {
                    if (f[17] <= 248500LL) {
                        if (f[19] <= 201500LL) {
                            if (f[19] <= 200500LL) {
                                if (f[1] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[9] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[17] <= 243500LL) {
                                return 1;
                            } else {
                                if (f[1] <= 111500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[16] <= 250500LL) {
                                if (f[16] <= 249500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 214000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 249500LL) {
                                if (f[0] <= 86500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 268500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[18] <= 728500LL) {
                        if (f[16] <= 327500LL) {
                            if (f[19] <= 326500LL) {
                                if (f[17] <= 293500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 25500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 540500LL) {
                                if (f[18] <= 539500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 590500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 730500LL) {
                            if (f[0] <= 22500LL) {
                                if (f[17] <= 729500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 729500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[16] <= 816000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 768500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[18] <= 319500LL) {
                    if (f[17] <= 318500LL) {
                        if (f[17] <= 304500LL) {
                            if (f[1] <= 32500LL) {
                                if (f[18] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[18] <= 309000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 222000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[1] <= 56000LL) {
                            if (f[19] <= 247000LL) {
                                if (f[1] <= 39000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[1] <= 46500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[17] <= 347500LL) {
                        if (f[17] <= 346500LL) {
                            return 1;
                        } else {
                            if (f[0] <= 194000LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[0] <= 238500LL) {
                            if (f[16] <= 839500LL) {
                                if (f[17] <= 838500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[16] <= 621000LL) {
                                if (f[5] <= 619500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        } else {
            return 0;
        }
    }
}


static __always_inline int eshield_rf_tree_3(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[17] <= 1024500LL) {
        if (f[17] <= 177500LL) {
            if (f[7] <= 7714388LL) {
                if (f[19] <= 34500LL) {
                    if (f[1] <= 4500LL) {
                        if (f[16] <= 73125LL) {
                            if (f[17] <= 172500LL) {
                                if (f[19] <= 9500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 18500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[1] <= 2500LL) {
                                return 1;
                            } else {
                                if (f[7] <= 124510LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 89500LL) {
                            if (f[5] <= 15000LL) {
                                return 1;
                            } else {
                                if (f[5] <= 77500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[17] <= 92500LL) {
                        if (f[19] <= 87500LL) {
                            if (f[16] <= 73500LL) {
                                if (f[18] <= 72500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[0] <= 3500LL) {
                                if (f[19] <= 89500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[18] <= 125500LL) {
                            return 1;
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[5] <= 165000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 126500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        } else {
            if (f[9] <= 1500LL) {
                if (f[19] <= 21500LL) {
                    if (f[2] <= 32500LL) {
                        if (f[20] <= 500LL) {
                            if (f[10] <= 500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 9500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[0] <= 8500LL) {
                        if (f[0] <= 6500LL) {
                            if (f[1] <= 500LL) {
                                if (f[18] <= 317500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[19] <= 26500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[0] <= 7500LL) {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 328000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 272500LL) {
                            if (f[10] <= 500LL) {
                                if (f[17] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 32500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 102500LL) {
                                if (f[17] <= 319500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 350500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[2] <= 3500LL) {
                    if (f[6] <= 1619285LL) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    return 0;
                }
            }
        }
    } else {
        if (f[6] <= 251051392000LL) {
            if (f[11] <= 62000LL) {
                if (f[13] <= 161LL) {
                    if (f[2] <= 72500LL) {
                        if (f[11] <= 27000LL) {
                            if (f[18] <= 42500LL) {
                                if (f[19] <= 20007LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[12] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[2] <= 78000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[5] <= 62026500LL) {
                        if (f[13] <= 169LL) {
                            if (f[17] <= 1278500LL) {
                                return 0;
                            } else {
                                if (f[7] <= 86375105LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[7] <= 185210LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 734875LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                return 1;
            }
        } else {
            if (f[2] <= 35000LL) {
                if (f[18] <= 192500LL) {
                    return 1;
                } else {
                    if (f[9] <= 4000LL) {
                        return 0;
                    } else {
                        if (f[7] <= 2816175656LL) {
                            if (f[5] <= 6985500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[16] <= 1166333LL) {
                                if (f[7] <= 5662310500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 217500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    }
}


static __always_inline int eshield_rf_tree_4(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[20] <= 500LL) {
                if (f[17] <= 80000LL) {
                    if (f[12] <= 1500LL) {
                        if (f[19] <= 26500LL) {
                            if (f[0] <= 15500LL) {
                                if (f[19] <= 8500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (f[17] <= 250000LL) {
                        if (f[17] <= 248000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[17] <= 426000LL) {
                            if (f[18] <= 418500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[3] <= 3500LL) {
                    if (f[6] <= 12468636LL) {
                        if (f[5] <= 192500LL) {
                            if (f[18] <= 43500LL) {
                                if (f[12] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[17] <= 102000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[16] <= 111250LL) {
                                if (f[5] <= 229000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 787LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 12493790LL) {
                            return 1;
                        } else {
                            if (f[0] <= 12500LL) {
                                if (f[18] <= 42500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[0] <= 12500LL) {
                        if (f[18] <= 41000LL) {
                            if (f[3] <= 5500LL) {
                                if (f[6] <= 20438954LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 48056LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[6] <= 649071LL) {
                            if (f[5] <= 728500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    }
                }
            }
        } else {
            if (f[5] <= 92500LL) {
                if (f[16] <= 87500LL) {
                    if (f[10] <= 500LL) {
                        if (f[9] <= 500LL) {
                            if (f[19] <= 73500LL) {
                                if (f[16] <= 72500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 16000LL) {
                            if (f[17] <= 84500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[0] <= 3500LL) {
                        if (f[1] <= 19500LL) {
                            if (f[16] <= 89000LL) {
                                return 0;
                            } else {
                                if (f[1] <= 4500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                if (f[18] <= 327500LL) {
                    if (f[1] <= 500LL) {
                        if (f[5] <= 165000LL) {
                            if (f[17] <= 142000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 163500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 240500LL) {
                                return 1;
                            } else {
                                if (f[18] <= 243000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 326500LL) {
                            if (f[0] <= 31500LL) {
                                if (f[19] <= 250500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 269500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 41500LL) {
                                return 0;
                            } else {
                                if (f[1] <= 25000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[10] <= 500LL) {
                            if (f[16] <= 395500LL) {
                                if (f[16] <= 394500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 814500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 350500LL) {
                            if (f[19] <= 349500LL) {
                                if (f[16] <= 336500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 21500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 727500LL) {
                                if (f[17] <= 965500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 730500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[19] <= 17500LL) {
            if (f[6] <= 26085242000LL) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (f[7] <= 215220648LL) {
                if (f[8] <= 42500LL) {
                    if (f[7] <= 154155484LL) {
                        if (f[16] <= 1162417LL) {
                            if (f[18] <= 52500LL) {
                                if (f[19] <= 52179LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 19000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 6880000LL) {
                                if (f[19] <= 62750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 1166417LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 1165583LL) {
                            if (f[18] <= 207500LL) {
                                if (f[18] <= 196500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 190693961LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 248708008000LL) {
                                if (f[7] <= 176604445LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (f[12] <= 35000LL) {
                    if (f[5] <= 6200000LL) {
                        return 0;
                    } else {
                        if (f[18] <= 192500LL) {
                            return 1;
                        } else {
                            if (f[7] <= 229829672LL) {
                                return 1;
                            } else {
                                if (f[16] <= 1163750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    return 1;
                }
            }
        }
    }
}


static __always_inline int eshield_rf_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    int votes = 0;
    votes += eshield_rf_tree_0(f);
    votes += eshield_rf_tree_1(f);
    votes += eshield_rf_tree_2(f);
    votes += eshield_rf_tree_3(f);
    votes += eshield_rf_tree_4(f);
    return (votes >= 3) ? 1 : 0;
}

static const __s64 nn_mean_x1000[] = { 12995LL, 7994LL, 64000LL, 64000LL, 0LL, 42171090LL, 3581916546464LL, 651805033LL, 27384LL, 0LL, 0LL, 36616LL, 27384LL, 427875LL, 572125LL, 427875LL, 5271386LL, 790708LL, 527139LL, 60000LL, 514LL };
static const __s64 nn_std_x1000[] = { 3093LL, 4611LL, 1LL, 1LL, 1LL, 21645308LL, 5304774666590LL, 807590532LL, 22815LL, 1LL, 1LL, 22815LL, 22815LL, 356482LL, 356482LL, 356482LL, 2705663LL, 405850LL, 270566LL, 1LL, 500LL };
static const __s64 nn_w0_q10[] = { -156LL, 767LL, 175LL, -160LL, -204LL, -114LL, -207LL, 121LL, 92LL, 796LL, -277LL, 241LL, -64LL, -131LL, -470LL, -143LL, 116LL, -284LL, 54LL, -55LL, 91LL, -62LL, -94LL, -155LL, -496LL, -269LL, -67LL, -18LL, -310LL, -179LL, -23LL, -329LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 283LL, -172LL, -6LL, -463LL, -164LL, -226LL, 210LL, -12LL, 295LL, -102LL, -326LL, -38LL, 234LL, 182LL, 52LL, 85LL, 667LL, -16LL, -954LL, -186LL, -1096LL, 247LL, -42LL, 576LL, 488LL, -100LL, -728LL, 77LL, -616LL, -1034LL, 181LL, -44LL, 1175LL, 450LL, -520LL, 673LL, -541LL, -106LL, 425LL, 791LL, 354LL, 696LL, -856LL, -868LL, -714LL, -804LL, 792LL, 502LL, -612LL, 16LL, -87LL, -284LL, -477LL, 89LL, 596LL, -366LL, -56LL, 212LL, -315LL, 370LL, 226LL, -309LL, -278LL, 26LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 363LL, -101LL, 379LL, -244LL, 32LL, -542LL, 120LL, 532LL, -128LL, 87LL, 464LL, 64LL, 180LL, -109LL, -60LL, 138LL, 125LL, 117LL, -152LL, -179LL, 23LL, 550LL, 549LL, 10LL, 45LL, -298LL, -482LL, 310LL, -68LL, -509LL, -604LL, 325LL, -613LL, -272LL, 21LL, 103LL, -38LL, -4LL, 405LL, -437LL, -216LL, 248LL, -80LL, 269LL, -25LL, -48LL, -611LL, 81LL, 12LL, -218LL, 409LL, -33LL, 487LL, -115LL, 13LL, 223LL, 135LL, -51LL, -48LL, 202LL, -25LL, -288LL, 396LL, -456LL, 158LL, 382LL, 323LL, -162LL, -563LL, 576LL, 171LL, 164LL, 311LL, 336LL, -372LL, -113LL, 134LL, -255LL, -548LL, 237LL, 343LL, -112LL, 192LL, -435LL, 87LL, 322LL, -275LL, -110LL, 287LL, 119LL, 150LL, -47LL, -97LL, -38LL, 83LL, 346LL, 286LL, 67LL, 143LL, -101LL, 238LL, 42LL, 188LL, 119LL, 297LL, -213LL, -115LL, -549LL, 83LL, -251LL, -200LL, 126LL, -192LL, -198LL, -253LL, -484LL, 258LL, -197LL, -285LL, -107LL, 198LL, -314LL, 89LL, -556LL, -351LL, 158LL, -138LL, 204LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, -236LL, 241LL, 162LL, 55LL, 254LL, -21LL, 2LL, 50LL, 103LL, 204LL, 104LL, 25LL, -509LL, -143LL, -352LL, -328LL };
static const __s64 nn_b0_q20[] = { 1333466LL, 477282LL, -435453LL, 104619LL, -7896LL, 214877LL, -8100LL, 826265LL, 21424LL, 521272LL, 115552LL, -607348LL, -573567LL, -264412LL, 1031798LL, 518264LL };
static const __s64 nn_w1_q10[] = { 941LL, -243LL, -450LL, 749LL, -541LL, -384LL, -436LL, -10LL, 695LL, 324LL, -78LL, 297LL, 378LL, -246LL, 8LL, 346LL, -892LL, -736LL, -410LL, -999LL, -370LL, 732LL, 559LL, -281LL, 839LL, -407LL, 279LL, 123LL, -434LL, 18LL, 60LL, 302LL, 47LL, 170LL, 0LL, -377LL, 302LL, 727LL, 1178LL, -121LL, 126LL, 528LL, -204LL, 697LL, 262LL, -235LL, -94LL, 155LL, -9LL, 673LL, -42LL, 613LL, -339LL, 220LL, -579LL, -611LL, 1215LL, -371LL, -191LL, 1224LL, 413LL, -583LL, -838LL, -183LL, 293LL, -47LL, 146LL, 466LL, 242LL, 160LL, -836LL, -74LL, 530LL, 247LL, -107LL, 793LL, -259LL, -643LL, -1307LL, 169LL, -114LL, -607LL, -262LL, 64LL, -389LL, 729LL, 894LL, -499LL, -385LL, 636LL, -168LL, -141LL, 243LL, 613LL, 1118LL, 209LL, -1228LL, -284LL, 241LL, -141LL, -135LL, 589LL, 823LL, -71LL, -1051LL, -151LL, -481LL, -953LL, -421LL, 693LL, 1170LL, 9LL, 904LL, -186LL, -39LL, 797LL, -301LL, 361LL, -588LL, 247LL, 107LL, 662LL, -16LL, 967LL, -550LL, -266LL, -64LL, -110LL };
static const __s64 nn_b1_q20[] = { 732947LL, 376655LL, -91375LL, 648078LL, 10229LL, 283013LL, -479739LL, -326264LL };
static const __s64 nn_w2_q10[] = { 1833LL, 977LL, -34LL, 763LL, -320LL, -982LL, -1165LL, -182LL };
static const __s64 nn_b2_q20 = 285139LL;

static __always_inline int eshield_nn_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT],
                                                 struct eshield_nn_scratch *sc)
{
    for (int i = 0; i < 21; i++) {
        __s64 diff = f[i] - nn_mean_x1000[i];
        __u64 adiff = diff < 0 ? (__u64)(-diff) : (__u64)diff;
        __u64 q = (adiff << 10) / (__u64)nn_std_x1000[i];
        sc->x[i] = diff < 0 ? -(__s64)q : (__s64)q;
    }

    for (int j = 0; j < 16; j++) {
        __s64 acc = nn_b0_q20[j];
        for (int i = 0; i < 21; i++)
            acc += sc->x[i] * nn_w0_q10[i * 16 + j];
        sc->h1[j] = acc > 0 ? (acc >> 10) : 0;
    }

    for (int k = 0; k < 8; k++) {
        __s64 acc = nn_b1_q20[k];
        for (int j = 0; j < 16; j++)
            acc += sc->h1[j] * nn_w1_q10[j * 8 + k];
        sc->h2[k] = acc > 0 ? (acc >> 10) : 0;
    }

    __s64 out = nn_b2_q20;
    for (int k = 0; k < 8; k++)
        out += sc->h2[k] * nn_w2_q10[k];
    return out > 0 ? 1 : 0;
}

#endif /* ESHIELD_ML_MODELS_H */
