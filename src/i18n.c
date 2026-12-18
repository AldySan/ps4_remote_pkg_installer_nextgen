/*
 * Remote PKG Installer NextGen
 * Copyright (c) 2025-present AldySan and contributors.
 * Licensed under the GNU General Public License v3.0. See LICENSE for details.
 */
#include "i18n.h"
#include "log.h"
#include "modules.h"

#ifdef __PS4__
#include <orbis/SystemService.h>
#include <orbis/_types/sys_service.h>
#include <orbis/_types/sysmodule.h>
#endif

static i18n_lang_t s_lang = I18N_LANG_EN;

static const char* const s_en[STR_COUNT] = {
    [STR_STATE_REGISTERED]    = "REGISTERED",
    [STR_STATE_DOWNLOADING]   = "DOWNLOADING",
    [STR_STATE_PAUSED]        = "PAUSED",
    [STR_STATE_COMPLETED]     = "COMPLETED",
    [STR_STATE_INSTALLED]     = "INSTALLED",
    [STR_STATE_FAILED]        = "FAILED",
    [STR_STATE_STOPPED]       = "STOPPED",
    [STR_STATE_UNKNOWN]       = "UNKNOWN",

    [STR_ERR_ALREADY_INSTALLED] = "Already installed",
    [STR_ERR_BGFT_UNAVAILABLE]  = "Transfer service unavailable",
    [STR_ERR_INVALID_STATE]     = "Not valid in this state",

    [STR_NET]         = "NET ",
    [STR_NET_ONLINE]  = " [ONLINE]",
    [STR_NET_OFFLINE] = "OFFLINE - waiting for link...",
    [STR_FREE]        = "FREE",
    [STR_JOBS]        = "JOBS",

    [STR_KV_VERSION]     = "VERSION",
    [STR_KV_TITLE_ID]    = "TITLE ID",
    [STR_KV_CONTENT_ID]  = "CONTENT ID",
    [STR_KV_TYPE]        = "TYPE",
    [STR_KV_SIZE]        = "SIZE",
    [STR_KV_TRANSFERRED] = "TRANSFERRED",
    [STR_KV_SPEED]       = "SPEED",
    [STR_KV_STATE]       = "STATE",
    [STR_KV_SOURCE]      = "SOURCE",
    [STR_PATCH_TAG]      = "  (patch)",
    [STR_UNTITLED]       = "(untitled)",
    [STR_ERROR_LABEL]    = "ERROR",

    [STR_EMPTY_TITLE] = "No transfers yet.",
    [STR_EMPTY_HINT]  = "Send installs from any device on this network:",
    [STR_RANGE_OF]    = "%d-%d of %d",
    [STR_ACTIVITY_LOG] = "ACTIVITY LOG",
    [STR_FOOTER_HELP] = "D-Pad Select   |   X Pause/Resume   |   O Stop   |   Square Retry   |   Triangle Details   |   OPTIONS Exit",
};

static const char* const s_pt[STR_COUNT] = {
    [STR_STATE_REGISTERED]    = "REGISTRADO",
    [STR_STATE_DOWNLOADING]   = "BAIXANDO",
    [STR_STATE_PAUSED]        = "PAUSADO",
    [STR_STATE_COMPLETED]     = "CONCLU\xc3\x8d" "DO",
    [STR_STATE_INSTALLED]     = "INSTALADO",
    [STR_STATE_FAILED]        = "FALHOU",
    [STR_STATE_STOPPED]       = "PARADO",
    [STR_STATE_UNKNOWN]       = "DESCONHECIDO",

    [STR_ERR_ALREADY_INSTALLED] = "J\xc3\xa1 instalado",
    [STR_ERR_BGFT_UNAVAILABLE]  = "Servi\xc3\xa7o de transfer\xc3\xaancia indispon\xc3\xadvel",
    [STR_ERR_INVALID_STATE]     = "N\xc3\xa3o permitido neste estado",

    [STR_NET]         = "REDE ",
    [STR_NET_ONLINE]  = " [ONLINE]",
    [STR_NET_OFFLINE] = "OFFLINE - aguardando rede...",
    [STR_FREE]        = "LIVRE",
    [STR_JOBS]        = "FILA",

    [STR_KV_VERSION]     = "VERS\xc3\x83O",
    [STR_KV_TITLE_ID]    = "TITLE ID",
    [STR_KV_CONTENT_ID]  = "CONTENT ID",
    [STR_KV_TYPE]        = "TIPO",
    [STR_KV_SIZE]        = "TAMANHO",
    [STR_KV_TRANSFERRED] = "TRANSFERIDO",
    [STR_KV_SPEED]       = "VELOCIDADE",
    [STR_KV_STATE]       = "ESTADO",
    [STR_KV_SOURCE]      = "ORIGEM",
    [STR_PATCH_TAG]      = "  (atualiza\xc3\xa7\xc3\xa3o)",
    [STR_UNTITLED]       = "(sem t\xc3\xadtulo)",
    [STR_ERROR_LABEL]    = "ERRO",

    [STR_EMPTY_TITLE] = "Nenhuma transfer\xc3\xaancia ainda.",
    [STR_EMPTY_HINT]  = "Envie instala\xc3\xa7\xc3\xb5" "es de qualquer aparelho da rede:",
    [STR_RANGE_OF]    = "%d-%d de %d",
    [STR_ACTIVITY_LOG] = "LOG DE ATIVIDADE",
    [STR_FOOTER_HELP] = "D-Pad Selecionar  |  X Pausar/Retomar  |  O Parar  |  Quadrado Reenviar  |  Tri\xc3\xa2ngulo Detalhes  |  OPTIONS Sair",
};

void i18n_init(void)
{
    s_lang = I18N_LANG_EN;

#ifdef __PS4__
    if (modules_is_loaded(ORBIS_SYSMODULE_INTERNAL_SYSTEM_SERVICE)) {
        int32_t lang = -1;
        if (sceSystemServiceParamGetInt(ORBIS_SYSTEM_SERVICE_PARAM_ID_LANG,
                                        &lang) == 0) {
            if (lang == ORBIS_SYSTEM_PARAM_LANG_PORTUGUESE_BR ||
                lang == ORBIS_SYSTEM_PARAM_LANG_PORTUGUESE_PT) {
                s_lang = I18N_LANG_PT;
            }
            LOG_INFO("ui language: %s (system lang id %d)",
                     s_lang == I18N_LANG_PT ? "pt" : "en", (int)lang);
        }
    }
#endif
}

i18n_lang_t i18n_lang(void)
{
    return s_lang;
}

const char* i18n_tr(i18n_str_t id)
{
    if (id < 0 || id >= STR_COUNT) {
        return "";
    }
    if (s_lang == I18N_LANG_PT && s_pt[id]) {
        return s_pt[id];
    }
    return s_en[id] ? s_en[id] : "";
}
