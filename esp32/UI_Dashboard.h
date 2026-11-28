// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ChespiDev

#ifndef UI_DASHBOARD_H
#define UI_DASHBOARD_H

#include <Arduino.h>

/**
 * @brief Panel de Control Principal del ESP32 (Home Dashboard)
 * Servido en http://esp32.local tras la conexión exitosa.
 * Arquitectura modular de aplicaciones/vistas independientes (App Launcher),
 * barra de estado compacta de alto rendimiento y módulo de prueba metodológico.
 * 100% offline y compatible con PROGMEM.
 */
const char PAGE_DASHBOARD[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 DevKit - Panel de Control</title>
  <style>
    :root {
      --bg: #070b13;
      --card-bg: rgba(15, 23, 42, 0.78);
      --card-border: rgba(255, 255, 255, 0.08);
      --primary: #3b82f6;
      --primary-hover: #2563eb;
      --accent-cyan: #06b6d4;
      --accent-purple: #8b5cf6;
      --accent-emerald: #10b981;
      --accent-amber: #f59e0b;
      --accent-rose: #f43f5e;
      --text: #f8fafc;
      --text-muted: #94a3b8;
      --font: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Oxygen, Ubuntu, Cantarell, sans-serif;
    }

    * { box-sizing: border-box; margin: 0; padding: 0; }

    body {
      background-color: var(--bg);
      background-image: 
        radial-gradient(at 0% 0%, rgba(59, 130, 246, 0.12) 0px, transparent 40%),
        radial-gradient(at 100% 0%, rgba(6, 182, 212, 0.1) 0px, transparent 40%),
        radial-gradient(at 50% 100%, rgba(139, 92, 246, 0.08) 0px, transparent 50%);
      font-family: var(--font);
      color: var(--text);
      min-height: 100vh;
      padding: 1.25rem;
    }

    .container {
      max-width: 1120px;
      margin: 0 auto;
    }

    /* BARRA SUPERIOR NAVBAR */
    .navbar {
      display: flex;
      justify-content: space-between;
      align-items: center;
      background: var(--card-bg);
      backdrop-filter: blur(14px);
      -webkit-backdrop-filter: blur(14px);
      border: 1px solid var(--card-border);
      border-radius: 14px;
      padding: 0.85rem 1.25rem;
      margin-bottom: 0.75rem;
      box-shadow: 0 10px 30px rgba(0, 0, 0, 0.3);
    }

    .nav-brand {
      display: flex;
      align-items: center;
      gap: 0.75rem;
      cursor: pointer;
    }

    .brand-icon {
      width: 36px;
      height: 36px;
      border-radius: 9px;
      background: linear-gradient(135deg, var(--primary), var(--accent-cyan));
      display: flex;
      align-items: center;
      justify-content: center;
      box-shadow: 0 0 14px rgba(59, 130, 246, 0.4);
    }

    .brand-text h1 {
      font-size: 1.05rem;
      font-weight: 700;
      letter-spacing: -0.02em;
    }

    .brand-text p {
      font-size: 0.72rem;
      color: var(--text-muted);
      letter-spacing: 0.03em;
    }

    .nav-actions {
      display: flex;
      align-items: center;
      gap: 0.75rem;
    }

    .btn-nav-home {
      background: rgba(255, 255, 255, 0.06);
      border: 1px solid var(--card-border);
      color: var(--text);
      padding: 0.4rem 0.85rem;
      border-radius: 8px;
      font-size: 0.8rem;
      font-weight: 600;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 0.4rem;
      transition: all 0.2s;
    }

    .btn-nav-home:hover {
      background: rgba(255, 255, 255, 0.12);
      border-color: rgba(255, 255, 255, 0.2);
    }

    .status-badge {
      display: inline-flex;
      align-items: center;
      gap: 0.45rem;
      background: rgba(16, 185, 129, 0.12);
      border: 1px solid rgba(16, 185, 129, 0.3);
      padding: 0.35rem 0.75rem;
      border-radius: 9999px;
      font-size: 0.75rem;
      font-weight: 600;
      color: #34d399;
    }

    .pulse-dot {
      width: 7px;
      height: 7px;
      background: #10b981;
      border-radius: 50%;
      box-shadow: 0 0 8px #10b981;
      animation: pulse 2s infinite;
    }

    @keyframes pulse {
      0%, 100% { opacity: 1; transform: scale(1); }
      50% { opacity: 0.4; transform: scale(0.85); }
    }

    /* 1. BARRA DE ESTADO COMPACTA (MÉTRICAS MINIMIZADAS) */
    .status-bar {
      display: grid;
      grid-template-columns: repeat(4, 1fr);
      gap: 0.6rem;
      margin-bottom: 1.25rem;
    }

    @media (max-width: 860px) {
      .status-bar {
        grid-template-columns: repeat(2, 1fr);
      }
    }

    @media (max-width: 480px) {
      .status-bar {
        grid-template-columns: 1fr;
      }
    }

    .status-chip {
      background: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 10px;
      padding: 0.55rem 0.85rem;
      display: flex;
      align-items: center;
      gap: 0.7rem;
      backdrop-filter: blur(10px);
      transition: all 0.2s;
    }

    .status-chip:hover {
      border-color: rgba(255, 255, 255, 0.16);
      background: rgba(30, 41, 59, 0.85);
    }

    .chip-icon {
      width: 28px;
      height: 28px;
      border-radius: 7px;
      display: flex;
      align-items: center;
      justify-content: center;
      flex-shrink: 0;
    }

    .chip-info {
      display: flex;
      flex-direction: column;
      min-width: 0;
      line-height: 1.2;
    }

    .chip-label {
      font-size: 0.65rem;
      text-transform: uppercase;
      font-weight: 700;
      color: var(--text-muted);
      letter-spacing: 0.04em;
    }

    .chip-val-row {
      display: flex;
      align-items: baseline;
      gap: 0.35rem;
      overflow: hidden;
      text-overflow: ellipsis;
      white-space: nowrap;
    }

    .chip-value {
      font-size: 0.88rem;
      font-weight: 700;
      color: #fff;
    }

    .chip-sub {
      font-size: 0.7rem;
      color: var(--accent-cyan);
    }

    /* BREADCRUMB / BARRA DE RETORNO EN VISTAS HIJAS */
    .view-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 1.25rem;
      padding: 0.5rem 0;
    }

    .btn-back {
      background: rgba(255, 255, 255, 0.06);
      border: 1px solid var(--card-border);
      color: var(--text);
      padding: 0.5rem 1rem;
      border-radius: 10px;
      font-size: 0.85rem;
      font-weight: 600;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 0.5rem;
      transition: all 0.2s;
    }

    .btn-back:hover {
      background: rgba(59, 130, 246, 0.2);
      border-color: rgba(59, 130, 246, 0.4);
      color: #93c5fd;
      transform: translateX(-2px);
    }

    .view-breadcrumb {
      font-size: 0.85rem;
      color: var(--text-muted);
      display: flex;
      align-items: center;
      gap: 0.45rem;
    }

    .view-breadcrumb a {
      color: var(--text-muted);
      text-decoration: none;
      cursor: pointer;
    }

    .view-breadcrumb a:hover {
      color: var(--text);
      text-decoration: underline;
    }

    .view-breadcrumb .current {
      color: #fff;
      font-weight: 600;
    }

    /* CONTENEDOR DE PÁGINAS / VISTAS */
    .view-section {
      display: none;
      animation: fadeIn 0.22s ease-in-out;
    }

    .view-section.active {
      display: block;
    }

    @keyframes fadeIn {
      from { opacity: 0; transform: translateY(4px); }
      to { opacity: 1; transform: translateY(0); }
    }

    /* 2. CATÁLOGO DE APLICACIONES / HUB DE INICIO */
    .hub-hero {
      margin-bottom: 1.5rem;
    }

    .hub-hero h2 {
      font-size: 1.45rem;
      font-weight: 800;
      letter-spacing: -0.02em;
    }

    .hub-hero p {
      font-size: 0.85rem;
      color: var(--text-muted);
      margin-top: 0.25rem;
    }

    .apps-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(320px, 1fr));
      gap: 1.25rem;
    }

    .app-card {
      background: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 16px;
      padding: 1.35rem;
      backdrop-filter: blur(14px);
      box-shadow: 0 10px 25px rgba(0, 0, 0, 0.25);
      cursor: pointer;
      display: flex;
      flex-direction: column;
      justify-content: space-between;
      position: relative;
      overflow: hidden;
      transition: all 0.25s ease;
    }

    .app-card:hover {
      transform: translateY(-3px);
      border-color: rgba(59, 130, 246, 0.4);
      box-shadow: 0 15px 35px rgba(59, 130, 246, 0.15);
    }

    .app-top {
      display: flex;
      align-items: flex-start;
      gap: 1rem;
      margin-bottom: 1rem;
    }

    .app-icon {
      width: 48px;
      height: 48px;
      border-radius: 12px;
      display: flex;
      align-items: center;
      justify-content: center;
      flex-shrink: 0;
      box-shadow: 0 6px 16px rgba(0, 0, 0, 0.3);
    }

    .app-meta {
      flex: 1;
    }

    .app-meta h3 {
      font-size: 1.15rem;
      font-weight: 700;
      color: #fff;
      display: flex;
      align-items: center;
      justify-content: space-between;
    }

    .app-badge {
      font-size: 0.65rem;
      font-weight: 700;
      text-transform: uppercase;
      padding: 0.2rem 0.5rem;
      border-radius: 6px;
      letter-spacing: 0.04em;
    }

    .app-meta p {
      font-size: 0.825rem;
      color: var(--text-muted);
      line-height: 1.45;
      margin-top: 0.35rem;
    }

    .app-footer {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding-top: 0.85rem;
      border-top: 1px solid rgba(255, 255, 255, 0.05);
      margin-top: 0.5rem;
    }

    .app-status-tag {
      font-size: 0.72rem;
      color: #94a3b8;
      display: flex;
      align-items: center;
      gap: 0.35rem;
    }

    .app-status-tag .dot {
      width: 6px;
      height: 6px;
      border-radius: 50%;
      background: #10b981;
    }

    .app-action-link {
      font-size: 0.825rem;
      font-weight: 700;
      color: var(--primary);
      display: inline-flex;
      align-items: center;
      gap: 0.35rem;
      transition: gap 0.2s;
    }

    .app-card:hover .app-action-link {
      gap: 0.55rem;
      color: #60a5fa;
    }

    /* PANELES DE CONTENIDO DE LAS VISTAS */
    .panel-card {
      background: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 16px;
      padding: 1.5rem;
      backdrop-filter: blur(14px);
      box-shadow: 0 15px 35px rgba(0, 0, 0, 0.3);
      margin-bottom: 1.5rem;
    }

    .panel-header {
      display: flex;
      flex-wrap: wrap;
      justify-content: space-between;
      align-items: center;
      gap: 1rem;
      margin-bottom: 1.25rem;
    }

    .panel-title h2 {
      font-size: 1.25rem;
      font-weight: 700;
      display: flex;
      align-items: center;
      gap: 0.6rem;
    }

    .panel-title p {
      font-size: 0.825rem;
      color: var(--text-muted);
      margin-top: 0.2rem;
    }

    .panel-actions {
      display: flex;
      align-items: center;
      gap: 0.75rem;
    }

    .search-input {
      background: rgba(0, 0, 0, 0.35);
      border: 1px solid var(--card-border);
      border-radius: 10px;
      padding: 0.55rem 0.85rem;
      color: var(--text);
      font-size: 0.85rem;
      outline: none;
      min-width: 200px;
    }

    .search-input:focus {
      border-color: var(--primary);
    }

    .btn-action {
      background: linear-gradient(135deg, var(--primary), var(--accent-cyan));
      color: #fff;
      border: none;
      padding: 0.55rem 1.15rem;
      border-radius: 10px;
      font-size: 0.85rem;
      font-weight: 600;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 0.5rem;
      box-shadow: 0 4px 14px rgba(59, 130, 246, 0.3);
      transition: all 0.2s;
    }

    .btn-action:hover { opacity: 0.92; transform: translateY(-1px); }
    .btn-action:disabled { opacity: 0.6; cursor: not-allowed; }

    .btn-secondary {
      background: rgba(255, 255, 255, 0.05);
      border: 1px solid var(--card-border);
      color: var(--text);
      box-shadow: none;
    }
    .btn-secondary:hover { background: rgba(255, 255, 255, 0.1); }

    .btn-danger {
      background: linear-gradient(135deg, #ef4444, #dc2626);
      color: #fff;
      box-shadow: 0 4px 14px rgba(239, 68, 68, 0.3);
    }

    /* TABLA WI-FI */
    .table-responsive {
      overflow-x: auto;
      border-radius: 10px;
      border: 1px solid var(--card-border);
    }

    table {
      width: 100%;
      border-collapse: collapse;
      font-size: 0.85rem;
      text-align: left;
    }

    thead {
      background: rgba(0, 0, 0, 0.35);
    }

    th {
      padding: 0.85rem 1rem;
      font-weight: 700;
      color: var(--text-muted);
      text-transform: uppercase;
      font-size: 0.725rem;
      letter-spacing: 0.04em;
      border-bottom: 1px solid var(--card-border);
    }

    td {
      padding: 0.85rem 1rem;
      border-bottom: 1px solid rgba(255, 255, 255, 0.04);
    }

    tbody tr:hover {
      background: rgba(255, 255, 255, 0.02);
    }

    .badge {
      display: inline-block;
      padding: 0.25rem 0.55rem;
      border-radius: 6px;
      font-size: 0.725rem;
      font-weight: 700;
    }

    .badge-green { background: rgba(16, 185, 129, 0.15); color: #34d399; }
    .badge-yellow { background: rgba(245, 158, 11, 0.15); color: #fbbf24; }
    .badge-red { background: rgba(239, 68, 68, 0.15); color: #f87171; }
    .badge-blue { background: rgba(59, 130, 246, 0.15); color: #60a5fa; }
    .badge-purple { background: rgba(139, 92, 246, 0.15); color: #c084fc; }

    /* BLE GRID */
    .ble-grid {
      display: flex;
      flex-direction: column;
      gap: 0.85rem;
    }

    .ble-card {
      background: rgba(0, 0, 0, 0.25);
      border: 1px solid var(--card-border);
      border-radius: 12px;
      padding: 1.15rem;
      transition: all 0.2s;
    }

    .ble-card:hover {
      border-color: rgba(59, 130, 246, 0.35);
      background: rgba(0, 0, 0, 0.35);
    }

    .ble-main-row {
      display: flex;
      flex-wrap: wrap;
      justify-content: space-between;
      align-items: center;
      gap: 1rem;
    }

    .ble-title-group {
      display: flex;
      align-items: center;
      gap: 0.85rem;
    }

    .ble-icon-circle {
      width: 40px;
      height: 40px;
      border-radius: 10px;
      background: rgba(59, 130, 246, 0.15);
      color: #60a5fa;
      display: flex;
      align-items: center;
      justify-content: center;
    }

    .ble-name-wrapper {
      display: flex;
      align-items: center;
      gap: 0.6rem;
    }

    .ble-dev-name {
      font-size: 1rem;
      font-weight: 700;
      color: #fff;
    }

    .ble-dev-mac {
      font-size: 0.775rem;
      color: var(--text-muted);
      font-family: monospace;
      margin-top: 0.15rem;
    }

    .btn-detail-toggle {
      background: rgba(255, 255, 255, 0.06);
      border: 1px solid var(--card-border);
      color: var(--text);
      padding: 0.25rem 0.6rem;
      border-radius: 6px;
      font-size: 0.725rem;
      font-weight: 600;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 0.35rem;
      transition: all 0.2s;
    }

    .btn-detail-toggle:hover {
      background: rgba(255, 255, 255, 0.12);
      color: #fff;
    }

    .ble-metrics-group {
      display: flex;
      align-items: center;
      gap: 0.6rem;
    }

    .distance-tag {
      font-size: 0.75rem;
      font-weight: 700;
      padding: 0.35rem 0.65rem;
      border-radius: 6px;
      display: inline-flex;
      align-items: center;
      gap: 0.3rem;
    }

    .ble-details-panel {
      margin-top: 1rem;
      padding-top: 1rem;
      border-top: 1px solid rgba(255, 255, 255, 0.06);
      display: none;
    }

    .ble-details-panel.open {
      display: block;
    }

    .details-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
      gap: 0.65rem;
    }

    .detail-item {
      background: rgba(0, 0, 0, 0.3);
      padding: 0.6rem 0.85rem;
      border-radius: 8px;
      border: 1px solid rgba(255, 255, 255, 0.04);
      display: flex;
      flex-direction: column;
      gap: 0.2rem;
    }

    .detail-item span:first-child {
      font-size: 0.675rem;
      color: var(--text-muted);
      text-transform: uppercase;
      font-weight: 600;
    }

    .detail-item span:last-child {
      color: #e2e8f0;
      font-family: monospace;
      font-size: 0.825rem;
      word-break: break-all;
    }

    /* 3. VISTA TEST FUNCTION */
    .test-box {
      background: rgba(0, 0, 0, 0.3);
      border: 1px solid var(--card-border);
      border-radius: 12px;
      padding: 1.25rem;
      margin-bottom: 1.25rem;
    }

    .form-group {
      margin-bottom: 1rem;
    }

    .form-group label {
      display: block;
      font-size: 0.8rem;
      font-weight: 700;
      color: var(--text);
      margin-bottom: 0.4rem;
      text-transform: uppercase;
      letter-spacing: 0.03em;
    }

    .form-select, .form-input {
      width: 100%;
      background: rgba(0, 0, 0, 0.4);
      border: 1px solid var(--card-border);
      border-radius: 10px;
      padding: 0.65rem 0.85rem;
      color: var(--text);
      font-size: 0.875rem;
      outline: none;
      transition: border-color 0.2s;
    }

    .form-select:focus, .form-input:focus {
      border-color: var(--accent-emerald);
    }

    .form-select option {
      background: #0f172a;
      color: #fff;
    }

    /* TERMINAL CONSOLE */
    .terminal {
      background: #020617;
      border: 1px solid rgba(255, 255, 255, 0.1);
      border-radius: 10px;
      padding: 1rem;
      font-family: "Courier New", Courier, monospace;
      font-size: 0.825rem;
      color: #38bdf8;
      max-height: 240px;
      overflow-y: auto;
      white-space: pre-wrap;
      word-break: break-all;
      box-shadow: inset 0 2px 8px rgba(0, 0, 0, 0.5);
    }

    .terminal-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 0.6rem;
      padding-bottom: 0.4rem;
      border-bottom: 1px solid rgba(255, 255, 255, 0.06);
      font-size: 0.72rem;
      color: var(--text-muted);
    }

    /* PESTAÑA SISTEMA */
    .sys-info-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
      gap: 1rem;
      margin-bottom: 1.25rem;
    }

    .sys-item {
      background: rgba(0, 0, 0, 0.3);
      border: 1px solid var(--card-border);
      border-radius: 10px;
      padding: 0.85rem 1rem;
    }

    .sys-item label {
      display: block;
      font-size: 0.7rem;
      color: var(--text-muted);
      text-transform: uppercase;
      font-weight: 600;
      margin-bottom: 0.25rem;
    }

    .sys-item span {
      font-size: 0.95rem;
      font-weight: 700;
      color: #fff;
    }

    /* TOAST */
    #toast {
      position: fixed;
      bottom: 2rem;
      right: 2rem;
      background: #1e293b;
      border: 1px solid rgba(255, 255, 255, 0.12);
      color: #fff;
      padding: 0.75rem 1.25rem;
      border-radius: 10px;
      font-size: 0.85rem;
      font-weight: 600;
      box-shadow: 0 10px 25px rgba(0,0,0,0.5);
      display: flex;
      align-items: center;
      gap: 0.5rem;
      opacity: 0;
      transform: translateY(10px);
      transition: all 0.25s ease;
      z-index: 9999;
    }

    #toast.show {
      opacity: 1;
      transform: translateY(0);
    }

    .spinning {
      animation: spin 1s linear infinite;
    }

    /* PESTAÑAS Y CONTROLES DEL TRANSMISOR NRF */
    .btn-nrf-tab {
      background: rgba(255, 255, 255, 0.05);
      border: 1px solid var(--card-border);
      color: var(--text-muted);
      padding: 0.55rem 1.15rem;
      border-radius: 9px;
      font-size: 0.85rem;
      font-weight: 600;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 0.5rem;
      transition: all 0.2s ease;
    }
    .btn-nrf-tab:hover { background: rgba(255, 255, 255, 0.1); color: #fff; }
    .btn-nrf-tab.active {
      background: linear-gradient(135deg, rgba(234, 88, 12, 0.25), rgba(249, 115, 22, 0.35));
      border-color: rgba(249, 115, 22, 0.6);
      color: #fb923c;
      box-shadow: 0 0 14px rgba(249, 115, 22, 0.25);
    }
    .tx-mode-card {
      background: rgba(0, 0, 0, 0.3);
      border: 1px solid var(--card-border);
      border-radius: 10px;
      padding: 0.9rem;
      cursor: pointer;
      transition: all 0.2s ease;
      display: flex;
      flex-direction: column;
      gap: 0.35rem;
    }
    .tx-mode-card:hover {
      background: rgba(255, 255, 255, 0.04);
      border-color: rgba(249, 115, 22, 0.4);
    }
    .tx-mode-card.selected {
      background: rgba(249, 115, 22, 0.12);
      border-color: #f97316;
      box-shadow: 0 0 14px rgba(249, 115, 22, 0.25);
    }
  </style>
</head>
<body>

  <div class="container">
    
    <!-- BARRA SUPERIOR NAVBAR -->
    <header class="navbar">
      <div class="nav-brand" onclick="navigateTo('home')">
        <div class="brand-icon">
          <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round">
            <rect x="4" y="4" width="16" height="16" rx="2"></rect>
            <rect x="9" y="9" width="6" height="6"></rect>
            <line x1="9" y1="1" x2="9" y2="4"></line>
            <line x1="15" y1="1" x2="15" y2="4"></line>
            <line x1="9" y1="20" x2="9" y2="23"></line>
            <line x1="15" y1="20" x2="15" y2="23"></line>
            <line x1="20" y1="9" x2="23" y2="9"></line>
            <line x1="20" y1="14" x2="23" y2="14"></line>
            <line x1="1" y1="9" x2="4" y2="9"></line>
            <line x1="1" y1="14" x2="4" y2="14"></line>
          </svg>
        </div>
        <div class="brand-text">
          <h1>ESP32 DevKit Core</h1>
          <p>Plataforma Modular de Desarrollo</p>
        </div>
      </div>

      <div class="nav-actions">
        <button class="btn-nav-home" id="btnNavHome" onclick="navigateTo('home')" style="display:none;">
          <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M3 9l9-7 9 7v11a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z"></path><polyline points="9 22 9 12 15 12 15 22"></polyline></svg>
          Inicio
        </button>
        <div class="status-badge">
          <span class="pulse-dot"></span>
          <span>En Línea</span>
        </div>
      </div>
    </header>

    <!-- 1. BARRA DE ESTADO COMPACTA (MÉTRICAS REDUCIDAS SIN PERDER DATOS) -->
    <section class="status-bar">
      <!-- CHIP WI-FI -->
      <div class="status-chip" title="Red Wi-Fi Conectada e IP Local">
        <div class="chip-icon" style="background: rgba(59, 130, 246, 0.15); color: #60a5fa;">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M5 12.55a11 11 0 0 1 14.08 0"></path>
            <path d="M1.42 9a16 16 0 0 1 21.16 0"></path>
            <path d="M8.53 16.11a6 6 0 0 1 6.95 0"></path>
            <line x1="12" y1="20" x2="12.01" y2="20"></line>
          </svg>
        </div>
        <div class="chip-info">
          <span class="chip-label">Red Wi-Fi</span>
          <div class="chip-val-row">
            <span class="chip-value" id="statSSID">...</span>
            <span class="chip-sub" id="statIP">IP: ...</span>
          </div>
        </div>
      </div>

      <!-- CHIP SEÑAL -->
      <div class="status-chip" title="Intensidad de señal RSSI y calidad de enlace">
        <div class="chip-icon" style="background: rgba(6, 182, 212, 0.15); color: #22d3ee;">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M2 20h20"></path>
            <path d="M5 20v-4"></path>
            <path d="M9 20v-8"></path>
            <path d="M13 20v-12"></path>
            <path d="M17 20v-16"></path>
          </svg>
        </div>
        <div class="chip-info">
          <span class="chip-label">Señal / RSSI</span>
          <div class="chip-val-row">
            <span class="chip-value" id="statRSSI">... dBm</span>
            <span class="chip-sub" id="statQuality">...%</span>
          </div>
        </div>
      </div>

      <!-- CHIP MEMORIA -->
      <div class="status-chip" title="Memoria RAM libre del microcontrolador">
        <div class="chip-icon" style="background: rgba(16, 185, 129, 0.15); color: #34d399;">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <rect x="2" y="2" width="20" height="8" rx="2" ry="2"></rect>
            <rect x="2" y="14" width="20" height="8" rx="2" ry="2"></rect>
            <line x1="6" y1="6" x2="6.01" y2="6"></line>
            <line x1="6" y1="18" x2="6.01" y2="18"></line>
          </svg>
        </div>
        <div class="chip-info">
          <span class="chip-label">RAM Libre</span>
          <div class="chip-val-row">
            <span class="chip-value" id="statHeap">... KB</span>
            <span class="chip-sub">/ 320 KB</span>
          </div>
        </div>
      </div>

      <!-- CHIP UPTIME -->
      <div class="status-chip" title="Tiempo de actividad ininterrumpido">
        <div class="chip-icon" style="background: rgba(139, 92, 246, 0.15); color: #c084fc;">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <circle cx="12" cy="12" r="10"></circle>
            <polyline points="12 6 12 12 16 14"></polyline>
          </svg>
        </div>
        <div class="chip-info">
          <span class="chip-label">Tiempo Activo</span>
          <div class="chip-val-row">
            <span class="chip-value" id="statUptime">00:00:00</span>
            <span class="chip-sub">esp32.local</span>
          </div>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- 2. VISTA PRINCIPAL: MENÚ DE FUNCIONES (APP HUB / LAUNCHER)       -->
    <!-- ================================================================= -->
    <main id="viewHome" class="view-section active">
      <div class="hub-hero">
        <h2>Funciones & Módulos Disponibles</h2>
        <p>Selecciona una función para abrir su interfaz de control dedicada.</p>
      </div>

      <div class="apps-grid">
        
        <!-- TARJETA 1: ESCÁNER WI-FI -->
        <article class="app-card" onclick="navigateTo('wifi')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #1d4ed8, #3b82f6); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <path d="M5 12.55a11 11 0 0 1 14.08 0"></path>
                  <path d="M1.42 9a16 16 0 0 1 21.16 0"></path>
                  <path d="M8.53 16.11a6 6 0 0 1 6.95 0"></path>
                  <line x1="12" y1="20" x2="12.01" y2="20"></line>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Escáner Wi-Fi</span>
                  <span class="app-badge badge-blue">RF 2.4 GHz</span>
                </h3>
                <p>Análisis en vivo del espectro de redes inalámbricas, intensidad RSSI, canales, BSSID y protocolos de seguridad.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag"><span class="dot"></span> Radio Activa</span>
            <span class="app-action-link">Abrir Función &rarr;</span>
          </div>
        </article>

        <!-- TARJETA 2: ESCÁNER BLE -->
        <article class="app-card" onclick="navigateTo('ble')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #0284c7, #06b6d4); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <polyline points="6.5 6.5 17.5 17.5 12 23 12 1 17.5 6.5 6.5 17.5"></polyline>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Escáner Bluetooth</span>
                  <span class="app-badge badge-blue">BLE 4.2 / 5</span>
                </h3>
                <p>Detección de periféricos, balizas y wearables con cálculo de distancia estimada (Log-Distance) y datos HEX de fabricante.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag"><span class="dot"></span> Radio BLE Lista</span>
            <span class="app-action-link">Abrir Función &rarr;</span>
          </div>
        </article>

        <!-- TARJETA 3: MÓDULO TEST (REQUERIMIENTO PUNTO 3) -->
        <article class="app-card" onclick="navigateTo('test')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #059669, #10b981); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <polygon points="12 2 2 7 12 12 22 7 12 2"></polygon>
                  <polyline points="2 17 12 22 22 17"></polyline>
                  <polyline points="2 12 12 17 22 12"></polyline>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Módulo Test</span>
                  <span class="app-badge badge-green">Metodológico</span>
                </h3>
                <p>Ejemplo interactivo con función C++ TestFunction(): control de LED GPIO 2, medición de microsegundos, eco y plantilla de código.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag"><span class="dot" style="background:#10b981"></span> TestFunction() Online</span>
            <span class="app-action-link" style="color:#34d399">Abrir Función &rarr;</span>
          </div>
        </article>

        <!-- TARJETA: ESCÁNER DE RED LOCAL (LAN) -->
        <article class="app-card" onclick="navigateTo('lan')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #4f46e5, #7c3aed); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <rect x="2" y="2" width="6" height="6" rx="1"></rect>
                  <rect x="16" y="2" width="6" height="6" rx="1"></rect>
                  <rect x="9" y="16" width="6" height="6" rx="1"></rect>
                  <path d="M5 8v3a1 1 0 0 0 1 1h12a1 1 0 0 0 1-1V8"></path>
                  <line x1="12" y1="12" x2="12" y2="16"></line>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Dispositivos en Wi-Fi (LAN)</span>
                  <span class="app-badge badge-purple">Capa 2 / ARP</span>
                </h3>
                <p>Descubre qué equipos están conectados a tu red Wi-Fi (smartphones, PCs, Smart TVs, consolas) con IP, MAC y fabricante.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag"><span class="dot" style="background:#a855f7"></span> Escáner ARP Listo</span>
            <span class="app-action-link" style="color:#c084fc">Abrir Función &rarr;</span>
          </div>
        </article>

        <!-- TARJETA 5: BALIZA BLE DE LABORATORIO (EDUCATIVA) -->
        <article class="app-card" onclick="navigateTo('jammer')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #059669, #10b981); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <path d="M12 2v4M12 18v4M4.93 4.93l2.83 2.83M16.24 16.24l2.83 2.83M2 12h4M18 12h4M4.93 19.07l2.83-2.83M16.24 7.76l2.83-2.83"></path>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Baliza BLE Lab</span>
                  <span class="app-badge badge-cyan" style="background:rgba(16,185,129,0.2); color:#6ee7b7; border-color:rgba(16,185,129,0.4);">Laboratorio / RF</span>
                </h3>
                <p>Emisor de baliza BLE educativa ("32LAB") con emisión de radio controlada a baja potencia y telemetría en tiempo real.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag"><span class="dot" style="background:#10b981"></span> Baliza Lista</span>
            <span class="app-action-link" style="color:#6ee7b7">Abrir Laboratorio &rarr;</span>
          </div>
        </article>

        <!-- TARJETA 6: ANALIZADOR RF 2.4 GHz (nRF24L01+ PA/LNA) -->
        <article class="app-card" onclick="navigateTo('nrf')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #ea580c, #f97316); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <path d="M4.93 19.07A10 10 0 0 1 12 16a10 10 0 0 1 7.07 3.07"></path>
                  <path d="M7.76 16.24A6 6 0 0 1 12 14a6 6 0 0 1 4.24 2.24"></path>
                  <circle cx="12" cy="12" r="2"></circle>
                  <path d="M12 2v4"></path>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Laboratorio RF 2.4 GHz</span>
                  <span class="app-badge" style="background:rgba(249,115,22,0.2); color:#fb923c; border:1px solid rgba(249,115,22,0.4);">nRF24L01+ PA/LNA</span>
                </h3>
                <p>Analizador de espectro (126 canales en vivo) y generador super custom de señales RF (CW, ESB, FHSS, BLE).</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag" id="nrfHubStatus"><span class="dot" style="background:#f97316"></span> SPI Activo</span>
            <span class="app-action-link" style="color:#fb923c">Abrir Laboratorio RF &rarr;</span>
          </div>
        </article>

        <!-- TARJETA 4: SISTEMA Y HARDWARE -->
        <article class="app-card" onclick="navigateTo('system')">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #d97706, #f59e0b); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <circle cx="12" cy="12" r="3"></circle>
                  <path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1 0 2.83 2 2 0 0 1-2.83 0l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-2 2 2 2 0 0 1-2-2v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83 0 2 2 0 0 1 0-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1-2-2 2 2 0 0 1 2-2h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 0-2.83 2 2 0 0 1 2.83 0l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 2-2 2 2 0 0 1 2 2v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 0 2 2 0 0 1 0 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 2 2 2 2 0 0 1-2 2h-.09a1.65 1.65 0 0 0-1.51 1z"></path>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>Sistema & Hardware</span>
                  <span class="app-badge badge-yellow">Diagnóstico</span>
                </h3>
                <p>Parámetros internos de la arquitectura ESP32, memoria Flash, MAC STA, restablecimiento de Wi-Fi y reinicio.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag"><span class="dot"></span> Dual Core 240MHz</span>
            <span class="app-action-link" style="color:#fbbf24">Abrir Función &rarr;</span>
          </div>
        </article>

        <!-- TARJETA 5: GUÍA METODOLÓGICA DE ESCALABILIDAD -->
        <article class="app-card" onclick="navigateTo('guide')" style="border-style: dashed; border-color: rgba(139, 92, 246, 0.35);">
          <div>
            <div class="app-top">
              <div class="app-icon" style="background: linear-gradient(135deg, #7c3aed, #8b5cf6); color: #fff;">
                <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                  <line x1="12" y1="5" x2="12" y2="19"></line>
                  <line x1="5" y1="12" x2="19" y2="12"></line>
                </svg>
              </div>
              <div class="app-meta">
                <h3>
                  <span>+ Agregar Función</span>
                  <span class="app-badge badge-purple">Metodología</span>
                </h3>
                <p>Aprende las 4 reglas estandarizadas para agregar infinitas funciones al menú sin que el código ni la UI se desborden.</p>
              </div>
            </div>
          </div>
          <div class="app-footer">
            <span class="app-status-tag" style="color:#c084fc;">Arquitectura Modular</span>
            <span class="app-action-link" style="color:#c084fc">Ver Guía &rarr;</span>
          </div>
        </article>

      </div>
    </main>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA 1: ESCÁNER WI-FI                                   -->
    <!-- ================================================================= -->
    <section id="viewWifi" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Escáner Wi-Fi</span>
        </div>
      </div>

      <div class="panel-card">
        <div class="panel-header">
          <div class="panel-title">
            <h2>
              <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#3b82f6" stroke-width="2.2">
                <path d="M5 12.55a11 11 0 0 1 14.08 0"></path>
                <path d="M1.42 9a16 16 0 0 1 21.16 0"></path>
                <path d="M8.53 16.11a6 6 0 0 1 6.95 0"></path>
                <line x1="12" y1="20" x2="12.01" y2="20"></line>
              </svg>
              Escáner de Espectro Wi-Fi (2.4 GHz)
            </h2>
            <p>Monitorea y analiza todas las redes inalámbricas al alcance del ESP32 con sus propiedades técnicas.</p>
          </div>
          <div class="panel-actions">
            <input type="text" id="wifiSearch" class="search-input" placeholder="Filtrar por SSID o Canal..." oninput="filterWifiList()">
            <button class="btn-action" id="btnWifiScan" onclick="triggerWifiScan()">
              <svg id="wifiSpinIcon" width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                <path d="M21.5 2v6h-6M2.5 22v-6h6M2 11.5a10 10 0 0 1 18.8-4.3M22 12.5a10 10 0 0 1-18.8 4.2"/>
              </svg>
              Escanear Redes
            </button>
          </div>
        </div>

        <div class="table-responsive">
          <table>
            <thead>
              <tr>
                <th>SSID (Nombre de Red)</th>
                <th>Intensidad / RSSI</th>
                <th>Canal</th>
                <th>Seguridad</th>
                <th>BSSID (Dirección MAC)</th>
              </tr>
            </thead>
            <tbody id="wifiTableBody">
              <tr>
                <td colspan="5" style="text-align:center; padding: 2.5rem; color: var(--text-muted);">
                  Haz clic en "Escanear Redes" para analizar el espectro Wi-Fi en tiempo real.
                </td>
              </tr>
            </tbody>
          </table>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA 2: ESCÁNER BLUETOOTH (BLE)                         -->
    <!-- ================================================================= -->
    <section id="viewBle" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Escáner Bluetooth (BLE)</span>
        </div>
      </div>

      <div class="panel-card">
        <div class="panel-header">
          <div class="panel-title">
            <h2>
              <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#06b6d4" stroke-width="2.2">
                <polyline points="6.5 6.5 17.5 17.5 12 23 12 1 17.5 6.5 6.5 17.5"></polyline>
              </svg>
              Escáner de Señales Bluetooth Low Energy
            </h2>
            <p>Descubre balizas, periféricos y wearables con cálculo de distancia estimada y análisis de paquetes de anuncio.</p>
          </div>
          <div class="panel-actions">
            <input type="text" id="bleSearch" class="search-input" placeholder="Buscar por Nombre o MAC..." oninput="filterBleList()">
            <button class="btn-action" id="btnBleScan" onclick="triggerBleScan()">
              <svg id="bleSpinIcon" width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                <circle cx="12" cy="12" r="10"></circle>
                <circle cx="12" cy="12" r="4"></circle>
                <line x1="4.93" y1="4.93" x2="9.17" y2="9.17"></line>
              </svg>
              Iniciar Escaneo BLE (4s)
            </button>
          </div>
        </div>

        <div id="bleResultsList" class="ble-grid">
          <div style="text-align:center; padding: 3rem 1rem; color: var(--text-muted); background: rgba(0,0,0,0.2); border-radius: 12px;">
            Presiona <strong>"Iniciar Escaneo BLE"</strong> para buscar dispositivos en el área.
          </div>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA 3: MÓDULO TEST (TESTFUNCTION)                      -->
    <!-- ================================================================= -->
    <section id="viewTest" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Módulo Test (TestFunction)</span>
        </div>
      </div>

      <div class="panel-card">
        <div class="panel-header">
          <div class="panel-title">
            <h2>
              <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#10b981" stroke-width="2.2">
                <polygon points="12 2 2 7 12 12 22 7 12 2"></polygon>
                <polyline points="2 17 12 22 22 17"></polyline>
                <polyline points="2 12 12 17 22 12"></polyline>
              </svg>
              Módulo de Prueba Metodológico (TestFunction)
            </h2>
            <p>Demuestra el ciclo completo: Petición Frontend &rarr; Endpoint REST &rarr; Ejecución C++ en ESP32 &rarr; Respuesta JSON.</p>
          </div>
        </div>

        <div class="test-box">
          <div style="display:grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 1rem;">
            
            <div class="form-group">
              <label for="testCommand">Acción a Ejecutar (TestFunction):</label>
              <select id="testCommand" class="form-select">
                <option value="1">1 - Ping y Medición de Latencia (C++)</option>
                <option value="2">2 - Destello de LED Físico (GPIO 2 Onboard)</option>
                <option value="3">3 - Eco y Procesamiento de Cadena</option>
                <option value="4">4 - Diagnóstico Profundo de Memoria Heap</option>
              </select>
            </div>

            <div class="form-group">
              <label for="testParam">Parámetro de Entrada (inputParam):</label>
              <input type="text" id="testParam" class="form-input" value="Hola ESP32 DevKit" placeholder="Escribe un dato para enviar...">
            </div>

          </div>

          <div style="display:flex; justify-content:flex-end; gap:0.75rem; margin-top:0.5rem;">
            <button class="btn-action" id="btnRunTest" onclick="runTestFunction()" style="background: linear-gradient(135deg, #059669, #10b981);">
              <svg id="testSpinIcon" width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><polygon points="5 3 19 12 5 21 5 3"></polygon></svg>
              Ejecutar TestFunction()
            </button>
          </div>
        </div>

        <!-- CONSOLA DE SALIDA -->
        <div style="margin-top: 1.25rem;">
          <div class="terminal-header">
            <span>📡 Consola de Respuesta del ESP32 (JSON en tiempo real)</span>
            <span id="testDurationTag" style="color:#34d399">Esperando ejecución...</span>
          </div>
          <div id="testOutputConsole" class="terminal">// Presiona "Ejecutar TestFunction()" para enviar la orden por HTTP POST al ESP32.
// La respuesta estructurada aparecerá aquí con los microsegundos exactos medidos en el chip.</div>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA 4: SISTEMA Y HARDWARE                              -->
    <!-- ================================================================= -->
    <section id="viewSystem" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Sistema & Hardware</span>
        </div>
      </div>

      <div class="panel-card">
        <div class="panel-header">
          <div class="panel-title">
            <h2>
              <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#f59e0b" stroke-width="2.2">
                <circle cx="12" cy="12" r="3"></circle>
                <path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1 0 2.83 2 2 0 0 1-2.83 0l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-2 2 2 2 0 0 1-2-2v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83 0 2 2 0 0 1 0-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1-2-2 2 2 0 0 1 2-2h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 0-2.83 2 2 0 0 1 2.83 0l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 2-2 2 2 0 0 1 2 2v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 0 2 2 0 0 1 0 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 2 2 2 2 0 0 1-2 2h-.09a1.65 1.65 0 0 0-1.51 1z"></path>
              </svg>
              Diagnóstico de Hardware y Operación
            </h2>
            <p>Parámetros internos de la arquitectura ESP32 DevKit V1 y opciones de gestión de red.</p>
          </div>
        </div>

        <div class="sys-info-grid">
          <div class="sys-item">
            <label>Modelo de Microcontrolador</label>
            <span id="sysChip">ESP32 (Dual Core)</span>
          </div>
          <div class="sys-item">
            <label>Frecuencia de CPU</label>
            <span id="sysCpu">240 MHz</span>
          </div>
          <div class="sys-item">
            <label>Memoria Flash SPI</label>
            <span id="sysFlash">4 MB</span>
          </div>
          <div class="sys-item">
            <label>Dirección MAC Wi-Fi (STA)</label>
            <span id="sysMac">...</span>
          </div>
          <div class="sys-item">
            <label>Versión de SDK / Core</label>
            <span id="sysSdk">ESP-IDF</span>
          </div>
          <div class="sys-item">
            <label>Firmware Base</label>
            <span>v1.0.0 Standard Core</span>
          </div>
        </div>

        <div style="display: flex; flex-wrap: wrap; gap: 1rem; margin-top: 1.5rem; padding-top: 1.5rem; border-top: 1px solid var(--card-border);">
          <button class="btn-action btn-secondary" onclick="resetWifiConfig()">
            <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M3 12a9 9 0 0 1 15-6.7L21 8M21 3v5h-5M21 12a9 9 0 0 1-15 6.7L3 16M3 21v-5h5"/>
            </svg>
            Reconfigurar Wi-Fi (Abrir Modo AP)
          </button>

          <button class="btn-action btn-danger" onclick="restartDevice()">
            <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18.36 6.64a9 9 0 1 1-12.73 0"></path>
              <line x1="12" y1="20" x2="12" y2="12"></line>
            </svg>
            Reiniciar ESP32
          </button>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA: ESCÁNER DE RED LOCAL (LAN / DISPOSITIVOS)         -->
    <!-- ================================================================= -->
    <section id="viewLan" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Dispositivos en Wi-Fi (LAN)</span>
        </div>
      </div>

      <div class="panel-card">
        <div class="panel-header">
          <div class="panel-title">
            <h2>
              <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#a855f7" stroke-width="2.2">
                <rect x="2" y="2" width="6" height="6" rx="1"></rect>
                <rect x="16" y="2" width="6" height="6" rx="1"></rect>
                <rect x="9" y="16" width="6" height="6" rx="1"></rect>
                <path d="M5 8v3a1 1 0 0 0 1 1h12a1 1 0 0 0 1-1V8"></path>
                <line x1="12" y1="12" x2="12" y2="16"></line>
              </svg>
              Dispositivos Conectados a la Misma Red Wi-Fi
            </h2>
            <p>Explora la subred local mediante sondeo ARP y paquetes de capa 2 para descubrir equipos activos, marcas y direcciones físicas.</p>
          </div>
          <div class="panel-actions">
            <input type="text" id="lanSearch" class="search-input" placeholder="Filtrar por IP, MAC o Fabricante..." oninput="filterLanList()">
            <button class="btn-action" id="btnLanScan" onclick="triggerLanScan()" style="background: linear-gradient(135deg, #6366f1, #8b5cf6);">
              <svg id="lanSpinIcon" width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2">
                <circle cx="12" cy="12" r="10"></circle>
                <path d="M12 2a10 10 0 0 1 10 10"></path>
              </svg>
              Escanear Mi Wi-Fi
            </button>
          </div>
        </div>

        <!-- BARRA DE INFORMACIÓN Y PROGRESO -->
        <div id="lanProgressBox" style="display:none; margin-bottom:1.25rem; background:rgba(0,0,0,0.3); border:1px solid rgba(139,92,246,0.3); border-radius:10px; padding:0.85rem 1rem;">
          <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem; font-size:0.8rem;">
            <span style="color:#c084fc; font-weight:600;" id="lanProgressLabel">Explorando 254 direcciones IP en la subred...</span>
            <span style="color:#fff; font-weight:700;" id="lanProgressPct">0%</span>
          </div>
          <div style="width:100%; height:6px; background:rgba(255,255,255,0.08); border-radius:3px; overflow:hidden;">
            <div id="lanProgressBar" style="width:0%; height:100%; background:linear-gradient(90deg, #6366f1, #a855f7); transition:width 0.3s;"></div>
          </div>
        </div>

        <div class="table-responsive">
          <table>
            <thead>
              <tr>
                <th>Dirección IP</th>
                <th>Fabricante Estimado (OUI)</th>
                <th>Dirección MAC</th>
                <th>Tipo de Equipo</th>
                <th>Latencia</th>
              </tr>
            </thead>
            <tbody id="lanTableBody">
              <tr>
                <td colspan="5" style="text-align:center; padding: 2.5rem; color: var(--text-muted);">
                  Presiona <strong>"Escanear Mi Wi-Fi"</strong> para descubrir todos los dispositivos conectados a tu red.
                </td>
              </tr>
            </tbody>
          </table>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA 5: GUÍA METODOLÓGICA DE ESCALABILIDAD              -->
    <!-- ================================================================= -->
    <section id="viewGuide" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Guía Metodológica</span>
        </div>
      </div>

      <div class="panel-card">
        <div class="panel-title" style="margin-bottom:1.25rem;">
          <h2>
            <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="#8b5cf6" stroke-width="2.2">
              <path d="M4 19.5A2.5 2.5 0 0 1 6.5 17H20"></path>
              <path d="M6.5 2H20v20H6.5A2.5 2.5 0 0 1 4 19.5v-15A2.5 2.5 0 0 1 6.5 2z"></path>
            </svg>
            Metodología para Agregar Nuevas Funciones
          </h2>
          <p>Sigue estos 4 pasos para que el sistema escale indefinidamente sin romper su estructura principal.</p>
        </div>

        <div style="display:flex; flex-direction:column; gap:1rem;">
          <div style="background:rgba(0,0,0,0.3); border:1px solid var(--card-border); border-radius:10px; padding:1rem;">
            <strong style="color:#60a5fa; display:block; margin-bottom:0.35rem;">Paso 1: Crear el módulo C++ (&lt;Nombre&gt;Manager.h)</strong>
            <p style="font-size:0.85rem; color:var(--text-muted); line-height:1.5;">Crea una clase con métodos estáticos en la carpeta <code>esp32/</code> (ejemplo: <code>SensorManager.h</code>). Implementa métodos que lean hardware y devuelvan cadenas JSON formateadas.</p>
          </div>

          <div style="background:rgba(0,0,0,0.3); border:1px solid var(--card-border); border-radius:10px; padding:1rem;">
            <strong style="color:#34d399; display:block; margin-bottom:0.35rem;">Paso 2: Registrar Rutas en WebPortal.h</strong>
            <p style="font-size:0.85rem; color:var(--text-muted); line-height:1.5;">Incluye tu cabecera en <code>WebPortal.h</code> y registra tus endpoints REST en el método <code>startStationMode()</code> usando <code>server.on("/api/...", HTTP_GET/POST, handler);</code>.</p>
          </div>

          <div style="background:rgba(0,0,0,0.3); border:1px solid var(--card-border); border-radius:10px; padding:1rem;">
            <strong style="color:#fbbf24; display:block; margin-bottom:0.35rem;">Paso 3: Crear la Tarjeta en el Menú de Inicio (UI_Dashboard.h)</strong>
            <p style="font-size:0.85rem; color:var(--text-muted); line-height:1.5;">En <code>UI_Dashboard.h</code>, añade un bloque <code>&lt;article class="app-card" onclick="navigateTo('tu-modulo')"&gt;</code> dentro de <code>apps-grid</code>.</p>
          </div>

          <div style="background:rgba(0,0,0,0.3); border:1px solid var(--card-border); border-radius:10px; padding:1rem;">
            <strong style="color:#c084fc; display:block; margin-bottom:0.35rem;">Paso 4: Crear la Vista Dedicada (&lt;section id="viewTuModulo"&gt;)</strong>
            <p style="font-size:0.85rem; color:var(--text-muted); line-height:1.5;">Crea un contenedor <code>&lt;section id="viewTuModulo" class="view-section"&gt;</code> con el botón de retorno y tu lógica JavaScript para interactuar con la API REST.</p>
          </div>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- VISTA DEDICADA: SIMULADOR JAMMER BLUETOOTH (DEMO FAKE)           -->
    <!-- ================================================================= -->
    <section id="viewJammer" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 12H5M12 19l-7-7 7-7"/></svg>
          Volver al Inicio
        </button>
        <div class="view-breadcrumb">
          <a onclick="navigateTo('home')">Inicio</a>
          <span>/</span>
          <span class="current">Baliza BLE de Laboratorio</span>
        </div>
      </div>

      <div style="background: rgba(16, 185, 129, 0.12); border: 1px solid rgba(16, 185, 129, 0.35); border-radius: 12px; padding: 1rem 1.25rem; margin-bottom: 1.5rem; display: flex; align-items: center; gap: 0.85rem;">
        <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="#10b981" stroke-width="2.2">
          <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
        </svg>
        <div style="font-size: 0.85rem; color: #a7f3d0; line-height: 1.4;">
          <strong style="color: #fff;">Modo Laboratorio Inofensivo:</strong> Este módulo emite una <strong>Baliza BLE Educativa real</strong> (nombre de anuncio: <code style="color:#6ee7b7; background:rgba(0,0,0,0.3); padding:2px 6px; border-radius:4px;">32LAB</code>) a potencia ultra baja. Puedes detectarla en tiempo real con tu móvil mediante <em>nRF Connect</em>, <em>LightBlue</em> o el escáner del dashboard sin interferir con otros dispositivos.
        </div>
      </div>

      <!-- PANEL DE CONTROL DE LA BALIZA DE LABORATORIO -->
      <div class="panel-card" style="margin-bottom: 1.5rem;">
        <div class="panel-header">
          <div class="panel-title">
            <h2>Configuración de Baliza BLE Educativa</h2>
            <p>Selecciona el canal de referencia y el nivel de potencia de transmisión de radiofrecuencia (dBm).</p>
          </div>
          <button id="btnToggleJammer" class="btn-action" onclick="toggleJammerSimulation()" style="background: linear-gradient(135deg, #059669, #10b981); box-shadow: 0 4px 14px rgba(16,185,129,0.4);">
            <svg id="jammerIconPlay" width="16" height="16" viewBox="0 0 24 24" fill="currentColor">
              <polygon points="5 3 19 12 5 21 5 3"></polygon>
            </svg>
            <span id="jammerBtnText">Iniciar Baliza</span>
          </button>
        </div>

        <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(240px, 1fr)); gap: 1rem; margin-top: 1rem;">
          <div>
            <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Canal BLE Didáctico:</label>
            <select id="jammerChannel" class="search-input" style="width:100%; cursor:pointer;">
              <option value="37">Canal 37 (2402 MHz - ADV Principal 1)</option>
              <option value="38">Canal 38 (2426 MHz - ADV Principal 2)</option>
              <option value="39">Canal 39 (2480 MHz - ADV Principal 3)</option>
              <option value="0">Rotación Estándar (Canales 37, 38, 39)</option>
            </select>
          </div>

          <div>
            <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Potencia de Transmisión (Tx Power):</label>
            <select id="jammerMode" class="search-input" style="width:100%; cursor:pointer;">
              <option value="Lab Beacon (Max: +9dBm)">Maxima (+9 dBm / Hasta ~12/18 metros)</option>
              <option value="Lab Beacon (Min: 6dBm)">Baja (6 dBm / Hasta ~10/15m)</option>
              <!--<option value="Lab Beacon (Mid: 0dBm)">Media (0 dBm / Habitación ~4m)</option>
              <option value="Lab Beacon (Max: +3dBm)">Normal (+3 dBm / Sala de Laboratorio)</option> -->
            </select>
          </div>
        </div>
      </div>

      <!-- TELEMETRÍA EN TIEMPO REAL DEL MÓDULO -->
      <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(180px, 1fr)); gap: 1rem; margin-bottom: 1.5rem;">
        <div class="panel-card" style="padding:1rem;">
          <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Estado Baliza</div>
          <div id="jammerMetricStatus" style="font-size:1.15rem; font-weight:700; color:#9ca3af; margin-top:0.35rem;">EN REPOSO</div>
        </div>
        <div class="panel-card" style="padding:1rem;">
          <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Frecuencia Base</div>
          <div id="jammerMetricFreq" style="font-size:1.15rem; font-weight:700; color:#60a5fa; margin-top:0.35rem;">2402 MHz</div>
        </div>
        <div class="panel-card" style="padding:1rem;">
          <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Señal Esperada (RSSI)</div>
          <div id="jammerMetricNoise" style="font-size:1.15rem; font-weight:700; color:#34d399; margin-top:0.35rem;">-92 dBm</div>
        </div>
        <div class="panel-card" style="padding:1rem;">
          <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Tasa de Emisión</div>
          <div id="jammerMetricPps" style="font-size:1.15rem; font-weight:700; color:#34d399; margin-top:0.35rem;">0 adv/s</div>
        </div>
      </div>

      <!-- VISUALIZADOR DE ACTIVIDAD ESPECTRAL -->
      <div class="panel-card">
        <div class="panel-title" style="margin-bottom: 1rem;">
          <h2>Actividad Espectral BLE (2.4 GHz)</h2>
          <p>Representación en tiempo real de la actividad en los canales de anuncio Bluetooth Low Energy.</p>
        </div>

        <div style="height: 120px; background: rgba(0,0,0,0.4); border: 1px solid var(--card-border); border-radius: 10px; display: flex; align-items: flex-end; justify-content: space-around; padding: 0.5rem; gap: 3px; overflow: hidden;" id="spectrumVisualizer">
        </div>

        <div style="display:flex; justify-content:space-between; margin-top:0.5rem; font-size:0.75rem; color:var(--text-muted); font-family:monospace;">
          <span>2.402 GHz (Ch 37)</span>
          <span>2.426 GHz (Ch 38)</span>
          <span>2.480 GHz (Ch 39)</span>
        </div>

        <!-- CONSOLA DE EVENTOS HACKER DEMO -->
        <div style="margin-top: 1.25rem;">
          <div style="font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Registro de Eventos de Simulación:</div>
          <div id="jammerConsoleLog" style="height: 110px; overflow-y: auto; background: #0b0f19; border: 1px solid rgba(239,68,68,0.25); border-radius: 8px; padding: 0.75rem; font-family: monospace; font-size: 0.775rem; color: #4ade80; line-height: 1.5;">
            <div>[SYS] Motor de simulación BluetoothFakeJammer listo.</div>
            <div>[SYS] Selecciona canal y presiona "Iniciar Simulación".</div>
          </div>
        </div>
      </div>
    </section>

    <!-- ================================================================= -->
    <!-- 8. VISTA DEDICADA: ANALIZADOR RF 2.4 GHz (nRF24L01+ PA/LNA)       -->
    <!-- ================================================================= -->
    <section id="viewNrf" class="view-section">
      <div class="view-header">
        <button class="btn-back" onclick="navigateTo('home')">
          <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><line x1="19" y1="12" x2="5" y2="12"></line><polyline points="12 19 5 12 12 5"></polyline></svg>
          Volver al Menú
        </button>
        <div class="view-title">
          <h2>Laboratorio RF 2.4 GHz (nRF24L01+ PA/LNA)</h2>
          <p>Exploración del espectro radioeléctrico en tiempo real y generador personalizable de señales RF</p>
        </div>
      </div>

      <!-- BARRA DE NAVEGACIÓN POR SUB-PESTAÑAS -->
      <div style="display: flex; gap: 0.65rem; margin-bottom: 1.5rem; border-bottom: 1px solid var(--card-border); padding-bottom: 0.85rem; flex-wrap: wrap; align-items: center;">
        <button id="btnTabNrfSpectrum" class="btn-nrf-tab active" onclick="switchNrfTab('spectrum')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 20v-6M6 20V10M18 20V4"></path></svg>
          Analizador de Espectro (126 Canales)
        </button>
        <button id="btnTabNrfTx" class="btn-nrf-tab" onclick="switchNrfTab('tx')">
          <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M4.93 4.93l2.83 2.83M16.24 16.24l2.83 2.83M2 12h4M18 12h4M4.93 19.07l2.83-2.83M16.24 7.76l2.83-2.83"></path><circle cx="12" cy="12" r="3"></circle></svg>
          Emisor RF Custom & Generador
          <span id="nrfTxLiveBadge" style="display:none; margin-left:0.35rem; padding:0.15rem 0.45rem; background:#ef4444; color:#fff; border-radius:10px; font-size:0.65rem; font-weight:700; text-transform:uppercase; animation:pulse 1s infinite;">ACTIVO</span>
        </button>
      </div>

      <!-- ================================================================= -->
      <!-- SUB-PESTAÑA 1: ANALIZADOR DE ESPECTRO 126 CANALES                 -->
      <!-- ================================================================= -->
      <div id="nrfTabSpectrumContent">
        <!-- MÉTRICAS DE ESTADO DEL MÓDULO NRF -->
        <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 1rem; margin-bottom: 1.5rem;">
          <div class="panel-card" style="padding:1rem;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Hardware de Radio</div>
            <div id="nrfMetricChip" style="font-size:1.1rem; font-weight:700; color:#fb923c; margin-top:0.35rem;">Detectando...</div>
            <div id="nrfMetricSpi" style="font-size:0.72rem; color:var(--text-muted); margin-top:0.2rem;">VSPI: CE 4, CSN 5</div>
          </div>
          <div class="panel-card" style="padding:1rem;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Canal Pico / Actividad</div>
            <div id="nrfMetricPeak" style="font-size:1.1rem; font-weight:700; color:#60a5fa; margin-top:0.35rem;">-</div>
            <div id="nrfMetricPeakInt" style="font-size:0.72rem; color:var(--text-muted); margin-top:0.2rem;">Intensidad: 0%</div>
          </div>
          <div class="panel-card" style="padding:1rem;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Tiempo de Barrido (126 Ch)</div>
            <div id="nrfMetricTime" style="font-size:1.1rem; font-weight:700; color:#34d399; margin-top:0.35rem;">0 ms</div>
            <div id="nrfMetricSweeps" style="font-size:0.72rem; color:var(--text-muted); margin-top:0.2rem;">Barrido por hardware</div>
          </div>
          <div class="panel-card" style="padding:1rem;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Emisión Portadora</div>
            <div id="nrfMetricCarrier" style="font-size:1.1rem; font-weight:700; color:#9ca3af; margin-top:0.35rem;">EN REPOSO</div>
            <div id="nrfMetricCarrierPower" style="font-size:0.72rem; color:var(--text-muted); margin-top:0.2rem;">0 dBm / Sin emisión</div>
          </div>
        </div>

        <!-- PANEL PRINCIPAL: ESPECTRO RF 126 CANALES -->
        <div class="panel-card" style="margin-bottom: 1.5rem;">
          <div class="panel-title" style="margin-bottom: 1rem; display:flex; justify-content:space-between; align-items:flex-start; flex-wrap:wrap; gap:1rem;">
            <div>
              <h2>Espectro Radioeléctrico 2.4 GHz en Vivo</h2>
              <p>Monitoreo de portadora RPD (&gt; -64 dBm) desde 2400 MHz (Ch 0) hasta 2525 MHz (Ch 125).</p>
            </div>
            <div style="display:flex; gap:0.5rem; align-items:center; flex-wrap:wrap;">
              <select id="nrfSweepSamples" class="search-input" style="padding:0.4rem 0.6rem; font-size:0.8rem; cursor:pointer;">
                <option value="20">Rápido (20 muestras)</option>
                <option value="30" selected>Equilibrado (30 muestras)</option>
                <option value="50">Preciso (50 muestras)</option>
              </select>
              <button class="btn-action" id="btnNrfToggleSweep" onclick="toggleNrfSpectrumLoop()" style="background:linear-gradient(135deg, #ea580c, #f97316);">
                <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polygon points="5 3 19 12 5 21 5 3"></polygon></svg>
                <span id="txtNrfToggleSweep">Iniciar Barrido Continuo</span>
              </button>
              <button class="btn-action btn-secondary" onclick="fetchNrfSpectrumOnce()">
                <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M23 4v6h-6"></path><path d="M20.49 15a9 9 0 1 1-2.12-9.36L23 10"></path></svg>
                Barrido Único
              </button>
            </div>
          </div>

          <!-- CANVAS GRÁFICO DEL ESPECTRO -->
          <div style="position:relative; width:100%; border-radius:10px; overflow:hidden; border:1px solid var(--card-border); background:#050811;">
            <canvas id="nrfCanvas" width="900" height="220" style="display:block; width:100%; height:220px; cursor:crosshair;"></canvas>
          </div>

          <!-- LEYENDA Y BANDAS SUPERPUESTAS -->
          <div style="display:flex; justify-content:space-between; align-items:center; flex-wrap:wrap; margin-top:0.75rem; gap:0.5rem; font-size:0.75rem; color:var(--text-muted);">
            <div style="display:flex; gap:1rem; align-items:center; flex-wrap:wrap;">
              <span style="display:inline-flex; align-items:center; gap:0.35rem;"><span style="width:10px; height:10px; background:rgba(59,130,246,0.5); border:1px solid #3b82f6; border-radius:2px;"></span> Wi-Fi (CH 1, 6, 11)</span>
              <span style="display:inline-flex; align-items:center; gap:0.35rem;"><span style="width:10px; height:10px; background:rgba(16,185,129,0.5); border:1px solid #10b981; border-radius:2px;"></span> BLE Adv (CH 37, 38, 39)</span>
              <span style="display:inline-flex; align-items:center; gap:0.35rem;"><span style="width:10px; height:10px; background:linear-gradient(to right, #06b6d4, #f59e0b, #ef4444); border-radius:2px;"></span> Intensidad RF (0% - 100%)</span>
            </div>
            <div style="font-family:monospace; color:#94a3b8;" id="nrfHoverInfo">Pasa el cursor sobre el gráfico para inspeccionar frecuencias</div>
          </div>

          <!-- MÉTRICAS DE INTERFERENCIA POR BANDA -->
          <div style="display:grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 1rem; margin-top: 1.25rem;">
            <!-- INTERFERENCIA WI-FI -->
            <div style="background:rgba(0,0,0,0.3); border:1px solid var(--card-border); border-radius:8px; padding:0.85rem;">
              <div style="font-size:0.75rem; font-weight:700; color:#60a5fa; margin-bottom:0.6rem; text-transform:uppercase;">Congestión Canales Wi-Fi (20 MHz)</div>
              <div style="display:flex; flex-direction:column; gap:0.5rem;">
                <div>
                  <div style="display:flex; justify-content:space-between; font-size:0.75rem; margin-bottom:0.25rem;"><span>Canal 1 (2412 MHz)</span><span id="wifiBarVal1">0%</span></div>
                  <div style="height:6px; background:#1e293b; border-radius:3px; overflow:hidden;"><div id="wifiBarFill1" style="width:0%; height:100%; background:#3b82f6; transition:width 0.3s;"></div></div>
                </div>
                <div>
                  <div style="display:flex; justify-content:space-between; font-size:0.75rem; margin-bottom:0.25rem;"><span>Canal 6 (2437 MHz)</span><span id="wifiBarVal6">0%</span></div>
                  <div style="height:6px; background:#1e293b; border-radius:3px; overflow:hidden;"><div id="wifiBarFill6" style="width:0%; height:100%; background:#3b82f6; transition:width 0.3s;"></div></div>
                </div>
                <div>
                  <div style="display:flex; justify-content:space-between; font-size:0.75rem; margin-bottom:0.25rem;"><span>Canal 11 (2462 MHz)</span><span id="wifiBarVal11">0%</span></div>
                  <div style="height:6px; background:#1e293b; border-radius:3px; overflow:hidden;"><div id="wifiBarFill11" style="width:0%; height:100%; background:#3b82f6; transition:width 0.3s;"></div></div>
                </div>
              </div>
            </div>

            <!-- ACTIVIDAD BALIZAS BLE -->
            <div style="background:rgba(0,0,0,0.3); border:1px solid var(--card-border); border-radius:8px; padding:0.85rem;">
              <div style="font-size:0.75rem; font-weight:700; color:#34d399; margin-bottom:0.6rem; text-transform:uppercase;">Actividad Anuncio BLE (Balizas & Smartphones)</div>
              <div style="display:flex; flex-direction:column; gap:0.5rem;">
                <div>
                  <div style="display:flex; justify-content:space-between; font-size:0.75rem; margin-bottom:0.25rem;"><span>BLE Ch 37 (2402 MHz)</span><span id="bleBarVal37">0%</span></div>
                  <div style="height:6px; background:#1e293b; border-radius:3px; overflow:hidden;"><div id="bleBarFill37" style="width:0%; height:100%; background:#10b981; transition:width 0.3s;"></div></div>
                </div>
                <div>
                  <div style="display:flex; justify-content:space-between; font-size:0.75rem; margin-bottom:0.25rem;"><span>BLE Ch 38 (2426 MHz)</span><span id="bleBarVal38">0%</span></div>
                  <div style="height:6px; background:#1e293b; border-radius:3px; overflow:hidden;"><div id="bleBarFill38" style="width:0%; height:100%; background:#10b981; transition:width 0.3s;"></div></div>
                </div>
                <div>
                  <div style="display:flex; justify-content:space-between; font-size:0.75rem; margin-bottom:0.25rem;"><span>BLE Ch 39 (2480 MHz)</span><span id="bleBarVal39">0%</span></div>
                  <div style="height:6px; background:#1e293b; border-radius:3px; overflow:hidden;"><div id="bleBarFill39" style="width:0%; height:100%; background:#10b981; transition:width 0.3s;"></div></div>
                </div>
              </div>
            </div>
          </div>
        </div>
      </div>

      <!-- ================================================================= -->
      <!-- SUB-PESTAÑA 2: EMISOR RF CUSTOM & GENERADOR DE SEÑALES            -->
      <!-- ================================================================= -->
      <div id="nrfTabTxContent" style="display:none;">
        
        <!-- HUD SUPERIOR EN VIVO DE TELEMETRÍA RF -->
        <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(210px, 1fr)); gap: 1rem; margin-bottom: 1.5rem;">
          <div class="panel-card" style="padding:1rem; border-left: 3px solid #f97316;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Estado del Transmisor</div>
            <div id="txHudStatus" style="font-size:1.15rem; font-weight:700; color:#9ca3af; margin-top:0.35rem; display:flex; align-items:center; gap:0.4rem;">
              <span id="txHudDot" style="width:9px; height:9px; border-radius:50%; background:#9ca3af; display:inline-block;"></span>
              EN REPOSO
            </div>
            <div id="txHudMode" style="font-size:0.75rem; color:var(--text-muted); margin-top:0.2rem;">Sin transmisión activa</div>
          </div>
          <div class="panel-card" style="padding:1rem; border-left: 3px solid #3b82f6;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Frecuencia Activa</div>
            <div id="txHudFreq" style="font-size:1.15rem; font-weight:700; color:#60a5fa; margin-top:0.35rem;">2437 MHz</div>
            <div id="txHudChannel" style="font-size:0.75rem; color:var(--text-muted); margin-top:0.2rem;">Canal RF 37 (Wi-Fi 6)</div>
          </div>
          <div class="panel-card" style="padding:1rem; border-left: 3px solid #10b981;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Potencia & Modulación</div>
            <div id="txHudPower" style="font-size:1.15rem; font-weight:700; color:#34d399; margin-top:0.35rem;">+20 dBm (100 mW)</div>
            <div id="txHudRate" style="font-size:0.75rem; color:var(--text-muted); margin-top:0.2rem;">1 Mbps • CRC 16-bit</div>
          </div>
          <div class="panel-card" style="padding:1rem; border-left: 3px solid #a855f7;">
            <div style="font-size:0.75rem; color:var(--text-muted); font-weight:600; text-transform:uppercase;">Paquetes & Seguridad</div>
            <div id="txHudPackets" style="font-size:1.15rem; font-weight:700; color:#c084fc; margin-top:0.35rem;">0 pkts (0 PPS)</div>
            <div id="txHudTimer" style="font-size:0.75rem; color:var(--text-muted); margin-top:0.2rem;">Corte térmico: Inactivo</div>
            <div style="height:3px; background:#1e293b; border-radius:2px; margin-top:0.35rem; overflow:hidden;">
              <div id="txTimerProgressBar" style="width:0%; height:100%; background:linear-gradient(to right, #10b981, #f59e0b, #ef4444); transition:width 0.5s;"></div>
            </div>
          </div>
        </div>

        <!-- PANEL DE PERFILES / PRESETS RÁPIDOS -->
        <div class="panel-card" style="margin-bottom: 1.5rem; background: rgba(249, 115, 22, 0.05); border-color: rgba(249, 115, 22, 0.3);">
          <div style="display:flex; justify-content:space-between; align-items:center; flex-wrap:wrap; gap:0.75rem;">
            <div>
              <div style="font-size:0.85rem; font-weight:700; color:#fb923c; display:flex; align-items:center; gap:0.4rem;">
                <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polygon points="12 2 15.09 8.26 22 9.27 17 14.14 18.18 21.02 12 17.77 5.82 21.02 7 14.14 2 9.27 8.91 8.26 12 2"></polygon></svg>
                Perfiles Rápidos de Transmisión (Presets de Laboratorio)
              </div>
              <div style="font-size:0.75rem; color:var(--text-muted); margin-top:0.15rem;">Carga configuraciones optimizadas o personaliza cada campo individualmente</div>
            </div>
            <div style="min-width:280px;">
              <select id="txPresetSelect" class="search-input" onchange="applyTxPreset(this.value)" style="width:100%; cursor:pointer; font-weight:600; color:#fb923c; border-color:rgba(249,115,22,0.4);">
                <option value="custom">🛠️ Configuración Personalizada (Libre)</option>
                <option value="cw_wifi">⚡ Portadora Continua CW - Wi-Fi Ch 6 (2437 MHz Max)</option>
                <option value="cw_ble37">📡 Portadora Continua CW - Baliza BLE Ch 37 (2402 MHz)</option>
                <option value="esb_burst" selected>💥 Ráfaga ESB Rápida (1 Mbps, 100 PPS, CRC 16)</option>
                <option value="esb_longrange">🚀 ESB Larga Distancia (250 Kbps, 20 PPS, +20 dBm)</option>
                <option value="hop_wifi">🔀 Salto Rápido Canales Wi-Fi 1-6-11 (Hopping 25ms)</option>
                <option value="hop_sweep">🌊 Barrido Completo 2.4 GHz (Ch 0-125 Hopping 15ms)</option>
                <option value="ble_beacon">📱 Baliza BLE Dmitry Grinberg (Canal 2 / 2402 MHz)</option>
              </select>
            </div>
          </div>
        </div>

        <!-- SELECTOR DE MODO DE TRANSMISIÓN (4 TARJETAS INTERACTIVAS) -->
        <div style="margin-bottom: 1.5rem;">
          <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.5rem; text-transform:uppercase;">Selecciona el Modo de Señal RF:</label>
          <div style="display:grid; grid-template-columns: repeat(auto-fit, minmax(220px, 1fr)); gap: 0.85rem;">
            
            <div id="modeCard0" class="tx-mode-card" onclick="selectTxMode(0)">
              <div style="display:flex; justify-content:space-between; align-items:center;">
                <span style="font-weight:700; font-size:0.9rem; color:#60a5fa;">Portadora Pura (CW)</span>
                <span style="font-size:0.7rem; padding:0.15rem 0.4rem; background:rgba(96,165,250,0.15); color:#60a5fa; border-radius:4px; font-weight:600;">Senoide RF</span>
              </div>
              <div style="font-size:0.75rem; color:var(--text-muted); line-height:1.4;">Onda continua sin modulación de datos. Ideal para probar PA/LNA, calibración y analizador de espectro SDR.</div>
            </div>

            <div id="modeCard1" class="tx-mode-card selected" onclick="selectTxMode(1)">
              <div style="display:flex; justify-content:space-between; align-items:center;">
                <span style="font-weight:700; font-size:0.9rem; color:#f97316;">Ráfaga ESB Packets</span>
                <span style="font-size:0.7rem; padding:0.15rem 0.4rem; background:rgba(249,115,22,0.15); color:#f97316; border-radius:4px; font-weight:600;">Enhanced ShockBurst</span>
              </div>
              <div style="font-size:0.75rem; color:var(--text-muted); line-height:1.4;">Paquetes modulados GFSK a frecuencia fija con dirección MAC RF de 5 bytes, payload dinámico y control de tasa PPS.</div>
            </div>

            <div id="modeCard2" class="tx-mode-card" onclick="selectTxMode(2)">
              <div style="display:flex; justify-content:space-between; align-items:center;">
                <span style="font-weight:700; font-size:0.9rem; color:#a855f7;">Salto de Frecuencia</span>
                <span style="font-size:0.7rem; padding:0.15rem 0.4rem; background:rgba(168,85,247,0.15); color:#c084fc; border-radius:4px; font-weight:600;">FHSS Ágil</span>
              </div>
              <div style="font-size:0.75rem; color:var(--text-muted); line-height:1.4;">Transmisión ágil alternando canales dentro de un rango a intervalos configurables en milisegundos.</div>
            </div>

            <div id="modeCard3" class="tx-mode-card" onclick="selectTxMode(3)">
              <div style="display:flex; justify-content:space-between; align-items:center;">
                <span style="font-weight:700; font-size:0.9rem; color:#10b981;">Baliza BLE Beacon</span>
                <span style="font-size:0.7rem; padding:0.15rem 0.4rem; background:rgba(16,185,129,0.15); color:#10b981; border-radius:4px; font-weight:600;">Bluetooth Adv</span>
              </div>
              <div style="font-size:0.75rem; color:var(--text-muted); line-height:1.4;">Emulación de paquetes BLE Advertisement decodificables por smartphones en canales de anuncio (37, 38, 39).</div>
            </div>

          </div>
          <input type="hidden" id="txSelectedMode" value="1">
        </div>

        <!-- FORMULARIO DE PERSONALIZACIÓN COMPLETA DE PARÁMETROS -->
        <div class="panel-card" style="margin-bottom: 1.5rem;">
          <div class="panel-title" style="margin-bottom: 1.25rem;">
            <h2>Parámetros Técnicos de Señal nRF24L01+</h2>
            <p>Personalización milimétrica de radiofrecuencia, potencia, tasas de datos, encapsulación y seguridad.</p>
          </div>

          <div style="display:grid; grid-template-columns: repeat(auto-fit, minmax(320px, 1fr)); gap: 1.5rem;">
            
            <!-- COLUMNA 1: RADIOFRECUENCIA, SALTO & AMPLIFICADOR -->
            <div style="display:flex; flex-direction:column; gap:1.15rem;">
              
              <!-- CANAL PRIMARIO / INICIAL -->
              <div>
                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem;">
                  <label id="txLblChannel" style="font-size:0.8rem; font-weight:600; color:var(--text-muted);">Canal RF / Frecuencia Portadora:</label>
                  <span id="txChDisplay" style="font-family:monospace; font-size:0.85rem; font-weight:700; color:#fb923c;">Canal 37 (2437 MHz)</span>
                </div>
                <input type="range" id="txChannelSlider" min="0" max="125" value="37" oninput="syncTxChannel(this.value)" style="width:100%; cursor:pointer;">
                <div style="display:flex; justify-content:space-between; font-size:0.7rem; color:var(--text-muted); margin-top:0.25rem;">
                  <span>Ch 0 (2400 MHz)</span>
                  <span>Ch 37 (Wi-Fi 6)</span>
                  <span>Ch 80 (BLE 39)</span>
                  <span>Ch 125 (2525 MHz)</span>
                </div>
              </div>

              <!-- CANAL FINAL (SOLO MODO SALTO HOPPING) -->
              <div id="txHopEndGroup" style="display:none;">
                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem;">
                  <label style="font-size:0.8rem; font-weight:600; color:#c084fc;">Canal Final de Salto (Límite Superior):</label>
                  <span id="txChEndDisplay" style="font-family:monospace; font-size:0.85rem; font-weight:700; color:#c084fc;">Canal 80 (2480 MHz)</span>
                </div>
                <input type="range" id="txChannelEndSlider" min="0" max="125" value="80" oninput="syncTxChannelEnd(this.value)" style="width:100%; cursor:pointer;">
              </div>

              <!-- INTERVALO DE SALTO (SOLO MODO SALTO) -->
              <div id="txHopIntervalGroup" style="display:none;">
                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem;">
                  <label style="font-size:0.8rem; font-weight:600; color:#c084fc;">Tiempo de Permanencia por Canal (Salto):</label>
                  <span id="txHopIntDisplay" style="font-family:monospace; font-size:0.85rem; font-weight:700; color:#c084fc;">30 ms</span>
                </div>
                <input type="range" id="txHopIntervalSlider" min="10" max="500" step="5" value="30" oninput="syncTxHopInterval(this.value)" style="width:100%; cursor:pointer;">
              </div>

              <!-- POTENCIA PA LEVEL -->
              <div>
                <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Potencia del Amplificador (PA Level):</label>
                <select id="txPowerLevel" class="search-input" style="width:100%; cursor:pointer;">
                  <option value="3" selected>🔥 Máxima (+20 dBm / 100 mW con PA/LNA)</option>
                  <option value="2">⚡ Alta (+14 dBm / 25 mW)</option>
                  <option value="1">🔋 Media (+8 dBm / 6 mW)</option>
                  <option value="0">🌱 Mínima (0 dBm / 1 mW - Banco de Pruebas)</option>
                </select>
                <div style="font-size:0.7rem; color:var(--text-muted); margin-top:0.25rem;">El módulo PA/LNA entrega +20 dBm en nivel 3 para cobertura superior a 200m en línea de vista.</div>
              </div>

              <!-- TASA DE DATOS EN EL AIRE (AIR DATA RATE) -->
              <div>
                <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Tasa de Datos en Aire (Air Data Rate):</label>
                <select id="txDataRate" class="search-input" style="width:100%; cursor:pointer;">
                  <option value="0" selected>1 Mbps (Estándar nRF24 - Cobertura & Sensibilidad balanceada)</option>
                  <option value="1">2 Mbps (Alta Velocidad - Mayor throughput & menor tiempo aire)</option>
                  <option value="2">250 Kbps (Largo Alcance Extremo - Sensibilidad -94 dBm)</option>
                </select>
              </div>

            </div>

            <!-- COLUMNA 2: PROTOCOLO, CARGA ÚTIL & SEGURIDAD TÉRMICA -->
            <div style="display:flex; flex-direction:column; gap:1.15rem;">
              
              <!-- TASA DE PAQUETES (PPS) -->
              <div id="txPpsGroup">
                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem;">
                  <label style="font-size:0.8rem; font-weight:600; color:var(--text-muted);">Tasa de Emisión de Paquetes (PPS):</label>
                  <span id="txPpsDisplay" style="font-family:monospace; font-size:0.85rem; font-weight:700; color:#34d399;">50 Paquetes / seg</span>
                </div>
                <input type="range" id="txPpsSlider" min="1" max="200" value="50" oninput="syncTxPps(this.value)" style="width:100%; cursor:pointer;">
              </div>

              <!-- CORTE DE SEGURIDAD TÉRMICA (AUTO-STOP) -->
              <div>
                <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Corte de Seguridad Térmica (Auto-Stop):</label>
                <select id="txAutoStop" class="search-input" style="width:100%; cursor:pointer;">
                  <option value="30" selected>⏱️ 30 Segundos (Recomendado - Protección Térmica)</option>
                  <option value="10">⏱️ 10 Segundos (Prueba de Campo Ultracorta)</option>
                  <option value="60">⏱️ 60 Segundos (1 Minuto)</option>
                  <option value="120">⏱️ 120 Segundos (2 Minutos)</option>
                  <option value="300">⏱️ 300 Segundos (5 Minutos)</option>
                  <option value="0">⚠️ Sin Límite (Manual - Monitorear temperatura del PA)</option>
                </select>
                <div style="font-size:0.7rem; color:var(--text-muted); margin-top:0.25rem;">Protege el chip RFX2401C de sobrecalentamiento en emisiones continuas de alta potencia.</div>
              </div>

              <!-- OPCIONES DE PROTOCOLO ESB: CRC Y AUTO-ACK -->
              <div id="txEsbOptionsGroup" style="display:grid; grid-template-columns: 1fr 1fr; gap:0.75rem;">
                <div>
                  <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Verificación CRC:</label>
                  <select id="txCrcLength" class="search-input" style="width:100%; cursor:pointer;">
                    <option value="2" selected>CRC 16-bit (ESB Estándar)</option>
                    <option value="1">CRC 8-bit</option>
                    <option value="0">Desactivado (Sin CRC)</option>
                  </select>
                </div>
                <div>
                  <label style="display:block; font-size:0.8rem; font-weight:600; color:var(--text-muted); margin-bottom:0.4rem;">Auto-Acknowledge:</label>
                  <div style="display:flex; align-items:center; height:38px; padding:0 0.75rem; background:rgba(0,0,0,0.25); border:1px solid var(--card-border); border-radius:8px; gap:0.5rem;">
                    <input type="checkbox" id="txAutoAck" style="transform:scale(1.2); cursor:pointer;">
                    <label for="txAutoAck" style="font-size:0.8rem; color:var(--text-muted); cursor:pointer;">Activar ACK</label>
                  </div>
                </div>
              </div>

              <!-- DIRECCIÓN DE TRANSMISIÓN (5 BYTES HEX) -->
              <div id="txAddressGroup">
                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem;">
                  <label style="font-size:0.8rem; font-weight:600; color:var(--text-muted);">Dirección Física RX Destino (5 Bytes HEX):</label>
                  <button type="button" onclick="randomizeTxAddress()" style="background:none; border:none; color:#60a5fa; font-size:0.75rem; cursor:pointer; text-decoration:underline;">Aleatoria</button>
                </div>
                <input type="text" id="txAddress" class="search-input" maxlength="10" value="E7E7E7E7E7" style="font-family:monospace; text-transform:uppercase; letter-spacing:2px; font-weight:700; width:100%;">
              </div>

              <!-- CARGA ÚTIL (PAYLOAD) -->
              <div id="txPayloadGroup">
                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.4rem;">
                  <label style="font-size:0.8rem; font-weight:600; color:var(--text-muted);">Carga Útil de Emisión (Payload - Máx 32 Bytes):</label>
                  <span id="txPayloadCount" style="font-family:monospace; font-size:0.75rem; color:var(--text-muted);">18/32 bytes</span>
                </div>
                <input type="text" id="txPayload" class="search-input" maxlength="32" value="ESP32_NRF_LAB_BURST" oninput="updatePayloadCount(this.value)" style="font-family:monospace; width:100%;">
              </div>

            </div>

          </div>

          <!-- BOTONERA DE CONTROL PRINCIPAL DE TRANSMISIÓN -->
          <div style="display:flex; gap:1rem; align-items:center; flex-wrap:wrap; margin-top:1.5rem; padding-top:1.25rem; border-top:1px solid var(--card-border);">
            <button class="btn-action" id="btnNrfStartTx" onclick="startCustomTransmitter()" style="background:linear-gradient(135deg, #ea580c, #f97316); padding:0.65rem 1.6rem; font-size:0.95rem; box-shadow: 0 0 16px rgba(249,115,22,0.3);">
              <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polygon points="5 3 19 12 5 21 5 3"></polygon></svg>
              <span id="txtNrfStartTx">Iniciar Emisión RF Custom</span>
            </button>
            <button class="btn-action btn-secondary" id="btnNrfStopTx" onclick="stopCustomTransmitter()" style="padding:0.65rem 1.4rem;">
              <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="6" y="6" width="12" height="12"></rect></svg>
              Detener Emisión
            </button>
            <div id="txLiveIndicator" style="display:none; align-items:center; gap:0.5rem; font-size:0.82rem; font-weight:700; color:#ef4444;">
              <span style="width:10px; height:10px; border-radius:50%; background:#ef4444; animation:pulse 1s infinite; display:inline-block;"></span>
              EMITIENDO SEÑAL EN VIVO POR ANTENA
            </div>
          </div>
        </div>

        <!-- CONSOLA DE EVENTOS Y TELEMETRÍA DEL TRANSMISOR -->
        <div class="panel-card">
          <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.5rem;">
            <div style="font-size:0.8rem; font-weight:600; color:var(--text-muted); text-transform:uppercase;">Registro de Telemetría Transmisor nRF24L01+:</div>
            <button onclick="clearTxConsole()" style="background:none; border:none; font-size:0.75rem; color:var(--text-muted); cursor:pointer;">Limpiar Consola</button>
          </div>
          <div id="txConsoleLog" style="height: 120px; overflow-y: auto; background: #0b0f19; border: 1px solid rgba(249,115,22,0.3); border-radius: 8px; padding: 0.75rem; font-family: monospace; font-size: 0.775rem; color: #fb923c; line-height: 1.5;">
            <div>[SYS] Motor de transmisión personalizable listo.</div>
            <div>[SYS] Configura los parámetros o elige un preset y presiona "Iniciar Emisión".</div>
          </div>
        </div>

      </div>
    </section>

  </div>

  <!-- TOAST NOTIFICACIONES -->
  <div id="toast">
    <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="#10b981" stroke-width="2.5"><polyline points="20 6 9 17 4 12"></polyline></svg>
    <span id="toastMsg">Notificación</span>
  </div>

  <script>
    let rawWifiData = [];
    let rawBleData = [];
    let rawLanData = [];
    let lanPollingInterval = null;

    // ================= SISTEMA DE NAVEGACIÓN MODULAR (ROUTER SPA) =================
    function navigateTo(viewName) {
      // Ocultar todas las vistas
      document.querySelectorAll('.view-section').forEach(sec => sec.classList.remove('active'));
      
      const targetId = (viewName === 'home') ? 'viewHome' : 'view' + viewName.charAt(0).toUpperCase() + viewName.slice(1);
      const targetEl = document.getElementById(targetId);
      
      if (targetEl) {
        targetEl.classList.add('active');
        window.scrollTo({ top: 0, behavior: 'smooth' });
      } else {
        document.getElementById('viewHome').classList.add('active');
      }

      // Control del botón "Inicio" en el Navbar superior
      const btnNavHome = document.getElementById('btnNavHome');
      if (btnNavHome) {
        btnNavHome.style.display = (viewName === 'home') ? 'none' : 'inline-flex';
      }

      // Gestión de escaneo nRF según vista activa
      if (viewName === 'nrf') {
        startNrfView();
      } else {
        pauseNrfScanner();
      }

      // Actualizar hash de la URL sin recargar la página para historial del navegador
      if (location.hash !== '#' + viewName) {
        history.pushState(null, '', '#' + viewName);
      }
    }

    // Soporte para botón Atrás/Adelante del navegador
    window.addEventListener('popstate', () => {
      const hash = location.hash.replace('#', '') || 'home';
      navigateTo(hash);
    });

    function showToast(msg) {
      const toast = document.getElementById('toast');
      document.getElementById('toastMsg').innerText = msg;
      toast.classList.add('show');
      setTimeout(() => toast.classList.remove('show'), 2800);
    }

    // ================= 1. TELEMETRÍA DEL SISTEMA (STATUS BAR) =================
    async function loadSystemStats() {
      try {
        const res = await fetch('/api/system/info');
        const data = await res.json();

        // Actualizar barra de estado compacta
        document.getElementById('statSSID').innerText = data.ssid || 'Desconectado';
        document.getElementById('statIP').innerText = 'IP: ' + (data.ip || '0.0.0.0');
        document.getElementById('statRSSI').innerText = (data.rssi || 0) + ' dBm';
        
        let q = 0;
        if (data.rssi >= -50) q = 100;
        else if (data.rssi <= -100) q = 0;
        else q = 2 * (data.rssi + 100);
        document.getElementById('statQuality').innerText = q + '%';

        document.getElementById('statHeap').innerText = Math.round(data.freeHeap / 1024) + ' KB';
        
        let sec = data.uptimeSec || 0;
        let hrs = Math.floor(sec / 3600);
        let mins = Math.floor((sec % 3600) / 60);
        let s = sec % 60;
        document.getElementById('statUptime').innerText = 
          `${String(hrs).padStart(2,'0')}:${String(mins).padStart(2,'0')}:${String(s).padStart(2,'0')}`;

        // Diagnóstico en pestaña sistema
        if (document.getElementById('sysChip')) {
          document.getElementById('sysChip').innerText = data.chipModel || 'ESP32';
          document.getElementById('sysCpu').innerText = data.cpuFreq + ' MHz';
          document.getElementById('sysFlash').innerText = Math.round(data.flashSize / (1024*1024)) + ' MB';
          document.getElementById('sysMac').innerText = data.mac || '-';
          document.getElementById('sysSdk').innerText = data.sdk || '-';
        }
      } catch (e) {
        console.error('Error al actualizar métricas:', e);
      }
    }

    // ================= ESCÁNER WI-FI =================
    async function triggerWifiScan() {
      const btn = document.getElementById('btnWifiScan');
      const icon = document.getElementById('wifiSpinIcon');
      const tbody = document.getElementById('wifiTableBody');

      btn.disabled = true;
      icon.classList.add('spinning');
      tbody.innerHTML = `
        <tr>
          <td colspan="5" style="text-align:center; padding: 2.5rem; color: #60a5fa;">
            <div style="font-weight:600; margin-bottom:0.4rem;">Analizando espectro Wi-Fi (2.4 GHz)...</div>
            <div style="font-size:0.8rem; color:var(--text-muted)">Por favor espera unos segundos.</div>
          </td>
        </tr>`;

      try {
        const res = await fetch('/api/wifi/scan');
        const data = await res.json();
        rawWifiData = data.networks || [];
        rawWifiData.sort((a, b) => b.rssi - a.rssi);
        renderWifiTable(rawWifiData);
        showToast(`${rawWifiData.length} redes Wi-Fi detectadas`);
      } catch (e) {
        tbody.innerHTML = `<tr><td colspan="5" style="text-align:center; padding: 2rem; color: #f87171;">Error al consultar redes Wi-Fi.</td></tr>`;
      } finally {
        btn.disabled = false;
        icon.classList.remove('spinning');
      }
    }

    function renderWifiTable(networks) {
      const tbody = document.getElementById('wifiTableBody');
      if (networks.length === 0) {
        tbody.innerHTML = `<tr><td colspan="5" style="text-align:center; padding: 2rem; color: var(--text-muted);">No se encontraron redes.</td></tr>`;
        return;
      }

      let html = '';
      networks.forEach(net => {
        let badgeClass = 'badge-green';
        if (net.rssi < -80) badgeClass = 'badge-red';
        else if (net.rssi < -65) badgeClass = 'badge-yellow';

        let secBadge = net.isSecure ? `<span class="badge badge-blue">${net.security}</span>` : `<span class="badge badge-green">Abierta</span>`;

        html += `
          <tr>
            <td>
              <strong style="color: #fff;">${net.ssid || '<i style="color:var(--text-muted)">[Red Oculta]</i>'}</strong>
            </td>
            <td>
              <span class="badge ${badgeClass}">${net.rssi} dBm (${net.quality}%)</span>
            </td>
            <td>Canal ${net.channel}</td>
            <td>${secBadge}</td>
            <td style="font-family: monospace; color: #94a3b8;">
              ${net.bssid}
              <button onclick="copyToClipboard('${net.bssid}')" title="Copiar MAC" style="background:none; border:none; color:var(--primary); cursor:pointer; margin-left: 0.35rem;">📋</button>
            </td>
          </tr>
        `;
      });
      tbody.innerHTML = html;
    }

    function filterWifiList() {
      const q = document.getElementById('wifiSearch').value.toLowerCase();
      const filtered = rawWifiData.filter(n => 
        (n.ssid && n.ssid.toLowerCase().includes(q)) || 
        String(n.channel).includes(q) || 
        (n.bssid && n.bssid.toLowerCase().includes(q))
      );
      renderWifiTable(filtered);
    }

    // ================= ESCÁNER BLUETOOTH (BLE) =================
    async function triggerBleScan() {
      const btn = document.getElementById('btnBleScan');
      const icon = document.getElementById('bleSpinIcon');
      const list = document.getElementById('bleResultsList');

      btn.disabled = true;
      icon.classList.add('spinning');
      list.innerHTML = `
        <div style="text-align:center; padding: 3rem 1rem; color: #06b6d4; background: rgba(0,0,0,0.25); border-radius: 12px;">
          <div style="font-size: 1rem; font-weight: 700;">Escaneo Bluetooth BLE en progreso (4s)...</div>
          <div style="font-size: 0.8rem; color: var(--text-muted); margin-top: 0.35rem;">Capturando paquetes de anuncio y estimando proximidad.</div>
        </div>
      `;

      try {
        const res = await fetch('/api/ble/scan');
        const data = await res.json();
        rawBleData = data.devices || [];
        rawBleData.sort((a, b) => b.rssi - a.rssi);
        renderBleList(rawBleData);
        showToast(`${rawBleData.length} dispositivos BLE detectados`);
      } catch (e) {
        list.innerHTML = `<div style="text-align:center; padding: 2rem; color: #f87171; background: rgba(0,0,0,0.2); border-radius: 12px;">Error al ejecutar escaneo BLE.</div>`;
      } finally {
        btn.disabled = false;
        icon.classList.remove('spinning');
      }
    }

    function renderBleList(devices) {
      const list = document.getElementById('bleResultsList');
      if (devices.length === 0) {
        list.innerHTML = `
          <div style="text-align:center; padding: 3rem 1rem; color: var(--text-muted); background: rgba(0,0,0,0.2); border-radius: 12px;">
            No se detectaron dispositivos Bluetooth activos en este ciclo.
          </div>
        `;
        return;
      }

      let html = '';
      devices.forEach((dev, idx) => {
        let distBadge = 'badge-green';
        if (dev.distance < 1.0) distBadge = 'badge-green';
        else if (dev.distance < 3.0) distBadge = 'badge-blue';
        else if (dev.distance < 8.0) distBadge = 'badge-yellow';
        else distBadge = 'badge-purple';

        html += `
          <div class="ble-card">
            <div class="ble-main-row">
              <div class="ble-title-group">
                <div class="ble-icon-circle">
                  <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <polyline points="6.5 6.5 17.5 17.5 12 23 12 1 17.5 6.5 6.5 17.5"></polyline>
                  </svg>
                </div>
                <div>
                  <div class="ble-name-wrapper">
                    <span class="ble-dev-name">${dev.name}</span>
                    <button class="btn-detail-toggle" onclick="toggleBleDetails(${idx})">
                      <svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"></circle><line x1="12" y1="16" x2="12" y2="12"></line><line x1="12" y1="8" x2="12.01" y2="8"></line></svg>
                      Detalles
                    </button>
                  </div>
                  <div class="ble-dev-mac">${dev.mac} (${dev.addrType})</div>
                </div>
              </div>

              <div class="ble-metrics-group">
                <span class="distance-tag ${distBadge}">
                  ~${dev.distance} m (${dev.distCategory})
                </span>
                <span class="badge badge-blue">
                  ${dev.rssi} dBm
                </span>
              </div>
            </div>

            <div id="bleDetails_${idx}" class="ble-details-panel">
              <div class="details-grid">
                <div class="detail-item">
                  <span>Dirección MAC</span>
                  <span>${dev.mac}</span>
                </div>
                <div class="detail-item">
                  <span>Tipo Dirección</span>
                  <span>${dev.addrType}</span>
                </div>
                <div class="detail-item">
                  <span>RSSI Medido</span>
                  <span>${dev.rssi} dBm</span>
                </div>
                <div class="detail-item">
                  <span>TxPower Calibrado</span>
                  <span>${dev.txPower !== null ? dev.txPower + ' dBm' : 'Estándar (-59 dBm)'}</span>
                </div>
                <div class="detail-item" style="grid-column: 1 / -1;">
                  <span>UUIDs de Servicios</span>
                  <span>${dev.serviceUUID || 'Ninguno anunciado'}</span>
                </div>
                <div class="detail-item" style="grid-column: 1 / -1;">
                  <span>Datos de Fabricante (HEX)</span>
                  <span>${dev.mfgData || 'Sin datos de fabricante'}</span>
                </div>
              </div>
            </div>
          </div>
        `;
      });
      list.innerHTML = html;
    }

    function toggleBleDetails(idx) {
      const el = document.getElementById(`bleDetails_${idx}`);
      if (el) el.classList.toggle('open');
    }

    function filterBleList() {
      const q = document.getElementById('bleSearch').value.toLowerCase();
      const filtered = rawBleData.filter(d => 
        (d.name && d.name.toLowerCase().includes(q)) || 
        (d.mac && d.mac.toLowerCase().includes(q))
      );
      renderBleList(filtered);
    }

    // ================= 3. MÓDULO TEST (TESTFUNCTION) =================
    async function runTestFunction() {
      const cmd = parseInt(document.getElementById('testCommand').value);
      const param = document.getElementById('testParam').value;
      const btn = document.getElementById('btnRunTest');
      const icon = document.getElementById('testSpinIcon');
      const consoleEl = document.getElementById('testOutputConsole');
      const tagEl = document.getElementById('testDurationTag');

      btn.disabled = true;
      icon.classList.add('spinning');
      tagEl.innerText = 'Enviando petición a TestFunction()...';

      const clientStart = performance.now();

      try {
        const payload = { command: cmd, param: param };
        const res = await fetch('/api/test/run', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify(payload)
        });

        const clientElapsedMs = Math.round(performance.now() - clientStart);
        const data = await res.json();

        tagEl.innerText = `HTTP ${res.status} OK | Cliente: ${clientElapsedMs}ms | ESP32: ${data.elapsedMicros || 0}µs`;

        const logEntry = `[${new Date().toLocaleTimeString()}] HTTP ${res.status} OK
Comando enviado: ${cmd} | Parámetro: "${param}"
Tiempo en ESP32: ${data.elapsedMicros} microsegundos (${(data.elapsedMicros/1000).toFixed(2)} ms)
LED pulsos: ${data.ledBlinks} | RAM Libre: ${Math.round(data.freeHeap/1024)} KB
Detalle: ${data.detail}

JSON Crudo recibido del ESP32:
${JSON.stringify(data, null, 2)}
---------------------------------------------------------------`;

        consoleEl.innerText = logEntry;
        showToast('TestFunction() completada con éxito');
      } catch (e) {
        tagEl.innerText = 'Error de comunicación';
        consoleEl.innerText = `[${new Date().toLocaleTimeString()}] ERROR: No se pudo comunicar con /api/test/run.\nDetalle: ${e.message}`;
        showToast('Error al ejecutar TestFunction()');
      } finally {
        btn.disabled = false;
        icon.classList.remove('spinning');
      }
    }

    function copyToClipboard(text) {
      navigator.clipboard.writeText(text).then(() => {
        showToast('Copiado al portapapeles');
      }).catch(() => {
        showToast('Error al copiar');
      });
    }

    // ================= 4. ESCÁNER DE RED LOCAL (LAN / DISPOSITIVOS) =================
    async function triggerLanScan() {
      const btn = document.getElementById('btnLanScan');
      const icon = document.getElementById('lanSpinIcon');
      const pBox = document.getElementById('lanProgressBox');
      const pBar = document.getElementById('lanProgressBar');
      const pPct = document.getElementById('lanProgressPct');
      const pLbl = document.getElementById('lanProgressLabel');
      const tbody = document.getElementById('lanTableBody');

      btn.disabled = true;
      icon.classList.add('spinning');
      pBox.style.display = 'block';
      pBar.style.width = '0%';
      pPct.innerText = '0%';
      pLbl.innerText = 'Iniciando barrido ARP de la subred...';

      tbody.innerHTML = `
        <tr>
          <td colspan="5" style="text-align:center; padding: 2.5rem; color: #a855f7;">
            <div style="font-weight:600; margin-bottom:0.4rem;">Sondeando dispositivos en tu red Wi-Fi...</div>
            <div style="font-size:0.8rem; color:var(--text-muted)">Consultando direcciones MAC y fabricantes. Esto toma ~4 segundos.</div>
          </td>
        </tr>
      `;

      try {
        const res = await fetch('/api/lan/scan', { method: 'POST' });
        const resData = await res.json();

        // Iniciar sondeo de progreso
        if (lanPollingInterval) clearInterval(lanPollingInterval);
        lanPollingInterval = setInterval(pollLanStatus, 600);
      } catch (e) {
        tbody.innerHTML = `<tr><td colspan="5" style="text-align:center; padding:2rem; color:#f87171;">Error al iniciar el escaneo de red.</td></tr>`;
        btn.disabled = false;
        icon.classList.remove('spinning');
        pBox.style.display = 'none';
      }
    }

    async function pollLanStatus() {
      try {
        const res = await fetch('/api/lan/devices');
        const data = await res.json();

        const pBar = document.getElementById('lanProgressBar');
        const pPct = document.getElementById('lanProgressPct');
        const pLbl = document.getElementById('lanProgressLabel');
        const btn = document.getElementById('btnLanScan');
        const icon = document.getElementById('lanSpinIcon');
        const pBox = document.getElementById('lanProgressBox');

        let prog = data.progress || 0;
        pBar.style.width = prog + '%';
        pPct.innerText = prog + '%';
        pLbl.innerText = `Sondeando ${data.subnet || 'red local'}... ${data.count || 0} dispositivos encontrados`;

        if (!data.isScanning) {
          clearInterval(lanPollingInterval);
          lanPollingInterval = null;
          btn.disabled = false;
          icon.classList.remove('spinning');
          pBox.style.display = 'none';

          rawLanData = data.devices || [];
          renderLanTable(rawLanData);
          showToast(`${rawLanData.length} equipos detectados en tu Wi-Fi`);
        }
      } catch (e) {
        console.error('Error al consultar estado LAN:', e);
      }
    }

    function renderLanTable(devices) {
      const tbody = document.getElementById('lanTableBody');
      if (devices.length === 0) {
        tbody.innerHTML = `<tr><td colspan="5" style="text-align:center; padding:2rem; color:var(--text-muted);">No se detectaron dispositivos adicionales.</td></tr>`;
        return;
      }

      let html = '';
      devices.forEach(dev => {
        let hostBadge = '<span class="badge badge-purple">Dispositivo LAN</span>';
        if (dev.isGateway) {
          hostBadge = '<span class="badge badge-blue">Router / Puerta de Enlace</span>';
        } else if (dev.isSelf) {
          hostBadge = '<span class="badge badge-green">Este ESP32 (Tú)</span>';
        }

        let vendorBadge = 'badge-yellow';
        if (dev.vendor.includes('Apple')) vendorBadge = 'badge-blue';
        else if (dev.vendor.includes('Samsung')) vendorBadge = 'badge-blue';
        else if (dev.vendor.includes('Espressif')) vendorBadge = 'badge-green';
        else if (dev.vendor.includes('Google') || dev.vendor.includes('Amazon')) vendorBadge = 'badge-purple';

        html += `
          <tr>
            <td>
              <strong style="color: #fff; font-family: monospace; font-size: 0.95rem;">${dev.ip}</strong>
            </td>
            <td>
              <span class="badge ${vendorBadge}" style="font-size:0.775rem;">${dev.vendor}</span>
            </td>
            <td style="font-family: monospace; color: #94a3b8;">
              ${dev.mac}
              <button onclick="copyToClipboard('${dev.mac}')" title="Copiar MAC" style="background:none; border:none; color:var(--primary); cursor:pointer; margin-left: 0.35rem;">📋</button>
            </td>
            <td>${hostBadge}</td>
            <td style="font-family: monospace; color: #34d399;">~${dev.pingMs} ms</td>
          </tr>
        `;
      });
      tbody.innerHTML = html;
    }

    function filterLanList() {
      const q = document.getElementById('lanSearch').value.toLowerCase();
      const filtered = rawLanData.filter(d => 
        (d.ip && d.ip.toLowerCase().includes(q)) || 
        (d.mac && d.mac.toLowerCase().includes(q)) || 
        (d.vendor && d.vendor.toLowerCase().includes(q)) ||
        (d.hostType && d.hostType.toLowerCase().includes(q))
      );
      renderLanTable(filtered);
    }

    // ================= 5. SIMULADOR JAMMER BLE (DEMO) =================
    let jammerActive = false;
    let jammerPollInterval = null;
    let spectrumBars = [];

    function initSpectrumBars() {
      const container = document.getElementById('spectrumVisualizer');
      if (!container || container.children.length > 0) return;
      container.innerHTML = '';
      for (let i = 0; i < 32; i++) {
        const bar = document.createElement('div');
        bar.style.flex = '1';
        bar.style.background = 'linear-gradient(to top, #1e293b, #334155)';
        bar.style.height = '8%';
        bar.style.borderRadius = '2px';
        bar.style.transition = 'height 0.15s ease';
        container.appendChild(bar);
        spectrumBars.push(bar);
      }
    }

    function logJammerEvent(msg) {
      const log = document.getElementById('jammerConsoleLog');
      if (!log) return;
      const d = new Date();
      const timeStr = d.toTimeString().split(' ')[0];
      const line = document.createElement('div');
      line.innerText = `[${timeStr}] ${msg}`;
      log.appendChild(line);
      log.scrollTop = log.scrollHeight;
    }

    async function toggleJammerSimulation() {
      const channel = document.getElementById('jammerChannel').value;
      const mode = document.getElementById('jammerMode').value;

      if (!jammerActive) {
        try {
          const res = await fetch('/api/jammer/start', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ channel: parseInt(channel), mode: mode })
          });
          const data = await res.json();
          jammerActive = true;
          updateJammerView(data);
          logJammerEvent(`BALIZA ACTIVA: "32LAB" transmitiendo en canales 37, 38, 39 | Potencia: ${mode}`);
          showToast('Baliza BLE Iniciada (32LAB)');
          if (jammerPollInterval) clearInterval(jammerPollInterval);
          jammerPollInterval = setInterval(pollJammerTelemetry, 800);
        } catch (e) {
          showToast('Error al iniciar baliza BLE');
        }
      } else {
        try {
          const res = await fetch('/api/jammer/stop', { method: 'POST' });
          const data = await res.json();
          jammerActive = false;
          clearInterval(jammerPollInterval);
          jammerPollInterval = null;
          updateJammerView(data);
          logJammerEvent('BALIZA DETENIDA: Emisión de radio apagada.');
          showToast('Baliza BLE Detenida');
        } catch (e) {
          showToast('Error al detener baliza');
        }
      }
    }

    async function pollJammerTelemetry() {
      if (!jammerActive) return;
      try {
        const res = await fetch('/api/jammer/status');
        const data = await res.json();
        updateJammerView(data);
      } catch (e) {
        console.error('Error al consultar telemetría de baliza:', e);
      }
    }

    function updateJammerView(data) {
      const btn = document.getElementById('btnToggleJammer');
      const btnText = document.getElementById('jammerBtnText');
      const stEl = document.getElementById('jammerMetricStatus');
      const frEl = document.getElementById('jammerMetricFreq');
      const nsEl = document.getElementById('jammerMetricNoise');
      const ppEl = document.getElementById('jammerMetricPps');

      initSpectrumBars();

      if (data.active) {
        jammerActive = true;
        btn.style.background = 'linear-gradient(135deg, #475569, #334155)';
        btnText.innerText = 'Detener Baliza';
        stEl.innerText = 'TRANSMITIENDO';
        stEl.style.color = '#10b981';
        frEl.innerText = data.frequencyMhz + ' MHz';
        nsEl.innerText = data.noiseDbm + ' dBm';
        nsEl.style.color = '#34d399';
        ppEl.innerText = data.packetsPerSecond.toLocaleString() + ' adv/s';

        // Animar barras de actividad espectral en los canales BLE de publicidad
        spectrumBars.forEach((bar, idx) => {
          // Destacar picos en los canales 37 (~2402 MHz), 38 (~2426 MHz) y 39 (~2480 MHz)
          const isAdvPeak = (idx === 1 || idx === 8 || idx === 18);
          const h = isAdvPeak ? (Math.floor(Math.random() * 30) + 65) : (Math.floor(Math.random() * 25) + 15);
          bar.style.height = h + '%';
          bar.style.background = isAdvPeak 
            ? 'linear-gradient(to top, #059669, #10b981)' 
            : 'linear-gradient(to top, #0284c7, #38bdf8)';
        });
      } else {
        jammerActive = false;
        btn.style.background = 'linear-gradient(135deg, #059669, #10b981)';
        btnText.innerText = 'Iniciar Baliza';
        stEl.innerText = 'EN REPOSO';
        stEl.style.color = '#9ca3af';
        frEl.innerText = data.frequencyMhz + ' MHz';
        nsEl.innerText = data.noiseDbm + ' dBm';
        nsEl.style.color = '#34d399';
        ppEl.innerText = '0 adv/s';

        // Reducir barras a nivel base de ruido ambiental
        spectrumBars.forEach(bar => {
          bar.style.height = (Math.floor(Math.random() * 8) + 4) + '%';
          bar.style.background = 'linear-gradient(to top, #1e293b, #334155)';
        });
      }
    }

    // ================= ACCIONES DE SISTEMA =================
    async function resetWifiConfig() {
      if (confirm('¿Restablecer configuración Wi-Fi? El ESP32 borrará las credenciales y reiniciará en modo Punto de Acceso.')) {
        try {
          await fetch('/api/system/reset-wifi', { method: 'POST' });
          alert('Credenciales borradas. Conéctate a la red ESP32-Config...');
          window.location.reload();
        } catch (e) {
          alert('Comando enviado.');
        }
      }
    }

    async function restartDevice() {
      if (confirm('¿Reiniciar el microcontrolador ESP32?')) {
        try {
          await fetch('/api/system/restart', { method: 'POST' });
          showToast('Reiniciando microcontrolador...');
          setTimeout(() => window.location.reload(), 4000);
        } catch (e) {
          showToast('Reiniciando...');
        }
      }
    }

    // Inicialización al cargar la página
    window.addEventListener('DOMContentLoaded', () => {
      // Rutas iniciales según Hash en URL (ej: #wifi, #ble, #test, #nrf)
      const initialView = location.hash.replace('#', '') || 'home';
      navigateTo(initialView);

      // Cargar métricas y auto-refresco
      loadSystemStats();
      setInterval(loadSystemStats, 4000);
      checkNrfStatus();
    });

    // ================= 7. CONTROLADOR NRF24L01+ RF 2.4 GHz =================
    let currentNrfTab = 'spectrum';
    let nrfSpectrumLoopActive = false;
    let nrfSweepTimeout = null;
    let currentNrfChannels = new Array(126).fill(0);
    let txTelemetryTimer = null;

    function startNrfView() {
      checkNrfStatus();
      pollTxStatus();
      if (currentNrfTab === 'spectrum' && !nrfSpectrumLoopActive) {
        toggleNrfSpectrumLoop();
      }
    }

    function pauseNrfScanner() {
      if (nrfSweepTimeout) {
        clearTimeout(nrfSweepTimeout);
        nrfSweepTimeout = null;
      }
      nrfSpectrumLoopActive = false;
      updateNrfSweepButtonState();
    }

    function switchNrfTab(tabName) {
      currentNrfTab = tabName;
      const btnSpec = document.getElementById('btnTabNrfSpectrum');
      const btnTx = document.getElementById('btnTabNrfTx');
      const specContent = document.getElementById('nrfTabSpectrumContent');
      const txContent = document.getElementById('nrfTabTxContent');

      if (tabName === 'spectrum') {
        if (btnSpec) btnSpec.classList.add('active');
        if (btnTx) btnTx.classList.remove('active');
        if (specContent) specContent.style.display = 'block';
        if (txContent) txContent.style.display = 'none';
        if (!nrfSpectrumLoopActive) toggleNrfSpectrumLoop();
      } else {
        if (btnTx) btnTx.classList.add('active');
        if (btnSpec) btnSpec.classList.remove('active');
        if (specContent) specContent.style.display = 'none';
        if (txContent) txContent.style.display = 'block';
        pauseNrfScanner();
        pollTxStatus();
      }
    }

    async function checkNrfStatus() {
      try {
        const res = await fetch('/api/nrf/status');
        const data = await res.json();
        
        const chipEl = document.getElementById('nrfMetricChip');
        const hubTag = document.getElementById('nrfHubStatus');
        
        if (data.connected) {
          if (chipEl) {
            chipEl.innerText = data.chipVariant;
            chipEl.style.color = '#34d399';
          }
          if (hubTag) {
            hubTag.innerHTML = '<span class="dot" style="background:#10b981"></span> Conectado';
          }
        } else {
          if (chipEl) {
            chipEl.innerText = 'No Detectado';
            chipEl.style.color = '#f87171';
          }
          if (hubTag) {
            hubTag.innerHTML = '<span class="dot" style="background:#ef4444"></span> No Conectado';
          }
        }

        const carEl = document.getElementById('nrfMetricCarrier');
        const carPowEl = document.getElementById('nrfMetricCarrierPower');
        if (data.isCarrierActive) {
          if (carEl) {
            carEl.innerText = 'TRANSMITIENDO';
            carEl.style.color = '#ef4444';
          }
          if (carPowEl) {
            carPowEl.innerText = data.carrierFreqMhz + ' MHz (' + data.carrierElapsedSec + 's activo)';
          }
        } else {
          if (carEl) {
            carEl.innerText = 'EN REPOSO';
            carEl.style.color = '#9ca3af';
          }
          if (carPowEl) {
            carPowEl.innerText = '0 dBm / Sin emisión';
          }
        }
      } catch (e) {
        console.error('Error al consultar estado nRF:', e);
      }
    }

    function updateNrfSweepButtonState() {
      const btn = document.getElementById('btnNrfToggleSweep');
      const txt = document.getElementById('txtNrfToggleSweep');
      if (!btn || !txt) return;

      if (nrfSpectrumLoopActive) {
        btn.style.background = 'linear-gradient(135deg, #ef4444, #dc2626)';
        txt.innerText = 'Pausar Barrido';
      } else {
        btn.style.background = 'linear-gradient(135deg, #ea580c, #f97316)';
        txt.innerText = 'Iniciar Barrido Continuo';
      }
    }

    function toggleNrfSpectrumLoop() {
      nrfSpectrumLoopActive = !nrfSpectrumLoopActive;
      updateNrfSweepButtonState();

      if (nrfSpectrumLoopActive) {
        runNrfSpectrumLoop();
      } else {
        if (nrfSweepTimeout) {
          clearTimeout(nrfSweepTimeout);
          nrfSweepTimeout = null;
        }
      }
    }

    async function runNrfSpectrumLoop() {
      if (!nrfSpectrumLoopActive) return;
      await fetchNrfSpectrumOnce();
      if (nrfSpectrumLoopActive) {
        nrfSweepTimeout = setTimeout(runNrfSpectrumLoop, 250);
      }
    }

    async function fetchNrfSpectrumOnce() {
      const samples = document.getElementById('nrfSweepSamples') ? document.getElementById('nrfSweepSamples').value : 30;
      try {
        const res = await fetch('/api/nrf/spectrum?samples=' + samples);
        const data = await res.json();

        if (data.connected && data.channels) {
          currentNrfChannels = data.channels;
          renderNrfSpectrumCanvas(data);

          if (document.getElementById('nrfMetricPeak')) {
            document.getElementById('nrfMetricPeak').innerText = 'Ch ' + data.peakChannel + ' (' + data.peakFreqMhz + ' MHz)';
          }
          if (document.getElementById('nrfMetricPeakInt')) {
            document.getElementById('nrfMetricPeakInt').innerText = 'Intensidad: ' + data.peakIntensity + '%';
          }
          if (document.getElementById('nrfMetricTime')) {
            document.getElementById('nrfMetricTime').innerText = data.durationMs + ' ms';
          }

          if (data.wifiInterference) {
            updateBar('wifiBarVal1', 'wifiBarFill1', data.wifiInterference.ch1);
            updateBar('wifiBarVal6', 'wifiBarFill6', data.wifiInterference.ch6);
            updateBar('wifiBarVal11', 'wifiBarFill11', data.wifiInterference.ch11);
          }

          if (data.bleInterference) {
            updateBar('bleBarVal37', 'bleBarFill37', data.bleInterference.ch37);
            updateBar('bleBarVal38', 'bleBarFill38', data.bleInterference.ch38);
            updateBar('bleBarVal39', 'bleBarFill39', data.bleInterference.ch39);
          }
        }
      } catch (e) {
        console.error('Error al obtener espectro nRF:', e);
      }
    }

    function updateBar(valId, fillId, val) {
      const valEl = document.getElementById(valId);
      const fillEl = document.getElementById(fillId);
      if (valEl) valEl.innerText = val + '%';
      if (fillEl) fillEl.style.width = val + '%';
    }

    function renderNrfSpectrumCanvas(data) {
      const canvas = document.getElementById('nrfCanvas');
      if (!canvas) return;
      const ctx = canvas.getContext('2d');
      const w = canvas.width;
      const h = canvas.height;

      ctx.fillStyle = '#050811';
      ctx.fillRect(0, 0, w, h);

      ctx.strokeStyle = 'rgba(255, 255, 255, 0.06)';
      ctx.lineWidth = 1;
      for (let p = 0; p <= 100; p += 25) {
        const y = h - (p / 100) * (h - 28) - 18;
        ctx.beginPath();
        ctx.moveTo(32, y);
        ctx.lineTo(w - 10, y);
        ctx.stroke();

        ctx.fillStyle = 'rgba(148, 163, 184, 0.5)';
        ctx.font = '9px monospace';
        ctx.fillText(p + '%', 4, y + 3);
      }

      const totalChannels = 126;
      const chartLeft = 32;
      const chartWidth = w - 42;
      const chartHeight = h - 34;
      const barWidth = chartWidth / totalChannels;

      // Bandas Wi-Fi
      ctx.fillStyle = 'rgba(59, 130, 246, 0.12)';
      ctx.fillRect(chartLeft + 7 * barWidth, 10, 10 * barWidth, chartHeight);
      ctx.fillRect(chartLeft + 32 * barWidth, 10, 10 * barWidth, chartHeight);
      ctx.fillRect(chartLeft + 57 * barWidth, 10, 10 * barWidth, chartHeight);

      // Bandas BLE
      ctx.fillStyle = 'rgba(16, 185, 129, 0.2)';
      ctx.fillRect(chartLeft + 2 * barWidth, 10, barWidth * 2, chartHeight);
      ctx.fillRect(chartLeft + 26 * barWidth, 10, barWidth * 2, chartHeight);
      ctx.fillRect(chartLeft + 80 * barWidth, 10, barWidth * 2, chartHeight);

      // Barras del espectro
      const channels = data.channels || [];
      for (let i = 0; i < totalChannels; i++) {
        const pct = channels[i] || 0;
        const barH = (pct / 100) * chartHeight;
        const x = chartLeft + i * barWidth;
        const y = h - 20 - barH;

        let col = '#06b6d4';
        if (pct > 65) col = '#ef4444';
        else if (pct > 35) col = '#f59e0b';
        else if (pct > 15) col = '#10b981';

        ctx.fillStyle = col;
        ctx.fillRect(x + 0.5, y, Math.max(1, barWidth - 1), barH);
      }

      ctx.fillStyle = '#64748b';
      ctx.font = '9px monospace';
      ctx.fillText('2.40G', chartLeft, h - 6);
      ctx.fillText('W1', chartLeft + 12 * barWidth - 8, h - 6);
      ctx.fillText('W6', chartLeft + 37 * barWidth - 8, h - 6);
      ctx.fillText('W11', chartLeft + 62 * barWidth - 8, h - 6);
      ctx.fillText('B39', chartLeft + 80 * barWidth - 8, h - 6);
      ctx.fillText('2.525G', w - 42, h - 6);
    }

    // Listener interactivo para canvas nRF
    window.addEventListener('load', () => {
      const nrfCanvasEl = document.getElementById('nrfCanvas');
      if (nrfCanvasEl) {
        nrfCanvasEl.addEventListener('mousemove', (e) => {
          const rect = nrfCanvasEl.getBoundingClientRect();
          const scaleX = nrfCanvasEl.width / rect.width;
          const x = (e.clientX - rect.left) * scaleX;
          const chartLeft = 32;
          const chartWidth = nrfCanvasEl.width - 42;
          const ch = Math.floor(((x - chartLeft) / chartWidth) * 126);

          if (ch >= 0 && ch < 126) {
            const freq = 2400 + ch;
            const val = currentNrfChannels[ch] || 0;
            let note = '';
            if (ch >= 7 && ch <= 17) note = ' [Wi-Fi CH 1]';
            else if (ch >= 32 && ch <= 42) note = ' [Wi-Fi CH 6]';
            else if (ch >= 57 && ch <= 67) note = ' [Wi-Fi CH 11]';
            else if (ch === 2) note = ' [BLE Adv CH 37]';
            else if (ch === 26) note = ' [BLE Adv CH 38]';
            else if (ch === 80) note = ' [BLE Adv CH 39]';

            const infoEl = document.getElementById('nrfHoverInfo');
            if (infoEl) {
              infoEl.innerText = `Canal ${ch} (${freq} MHz): Intensidad ${val}%${note}`;
            }
          }
        });
      }
    });

    // ================= FUNCIONES DEL TRANSMISOR CUSTOM NRF24L01+ =================
    function selectTxMode(modeInt) {
      document.getElementById('txSelectedMode').value = modeInt;
      for (let i = 0; i <= 3; i++) {
        const card = document.getElementById('modeCard' + i);
        if (card) {
          if (i === modeInt) card.classList.add('selected');
          else card.classList.remove('selected');
        }
      }

      const hopEndGroup = document.getElementById('txHopEndGroup');
      const hopIntGroup = document.getElementById('txHopIntervalGroup');
      const ppsGroup = document.getElementById('txPpsGroup');
      const esbGroup = document.getElementById('txEsbOptionsGroup');
      const addrGroup = document.getElementById('txAddressGroup');
      const payGroup = document.getElementById('txPayloadGroup');
      const lblCh = document.getElementById('txLblChannel');

      if (modeInt === 0) { // CW Portadora
        if (hopEndGroup) hopEndGroup.style.display = 'none';
        if (hopIntGroup) hopIntGroup.style.display = 'none';
        if (ppsGroup) ppsGroup.style.display = 'none';
        if (esbGroup) esbGroup.style.display = 'none';
        if (addrGroup) addrGroup.style.display = 'none';
        if (payGroup) payGroup.style.display = 'none';
        if (lblCh) lblCh.innerText = 'Canal RF / Portadora Senoidal Pura:';
      } else if (modeInt === 1) { // Ráfaga ESB Packets
        if (hopEndGroup) hopEndGroup.style.display = 'none';
        if (hopIntGroup) hopIntGroup.style.display = 'none';
        if (ppsGroup) ppsGroup.style.display = 'block';
        if (esbGroup) esbGroup.style.display = 'grid';
        if (addrGroup) addrGroup.style.display = 'block';
        if (payGroup) payGroup.style.display = 'block';
        if (lblCh) lblCh.innerText = 'Canal RF de Transmisión ESB:';
      } else if (modeInt === 2) { // FHSS Salto de Frecuencia
        if (hopEndGroup) hopEndGroup.style.display = 'block';
        if (hopIntGroup) hopIntGroup.style.display = 'block';
        if (ppsGroup) ppsGroup.style.display = 'block';
        if (esbGroup) esbGroup.style.display = 'grid';
        if (addrGroup) addrGroup.style.display = 'block';
        if (payGroup) payGroup.style.display = 'block';
        if (lblCh) lblCh.innerText = 'Canal Inicial de Salto (Límite Inferior):';
      } else if (modeInt === 3) { // Baliza BLE Beacon
        if (hopEndGroup) hopEndGroup.style.display = 'none';
        if (hopIntGroup) hopIntGroup.style.display = 'none';
        if (ppsGroup) ppsGroup.style.display = 'block';
        if (esbGroup) esbGroup.style.display = 'none';
        if (addrGroup) addrGroup.style.display = 'none';
        if (payGroup) payGroup.style.display = 'block';
        if (lblCh) lblCh.innerText = 'Canal de Baliza (2=BLE37, 26=BLE38, 80=BLE39):';
      }
    }

    function syncTxChannel(val) {
      val = parseInt(val);
      const freq = 2400 + val;
      let label = `Canal ${val} (${freq} MHz)`;
      if (val === 2) label += ' [BLE 37]';
      else if (val === 26) label += ' [BLE 38]';
      else if (val === 80) label += ' [BLE 39]';
      else if (val >= 7 && val <= 17) label += ' [Wi-Fi 1]';
      else if (val >= 32 && val <= 42) label += ' [Wi-Fi 6]';
      else if (val >= 57 && val <= 67) label += ' [Wi-Fi 11]';
      const el = document.getElementById('txChDisplay');
      if (el) el.innerText = label;
    }

    function syncTxChannelEnd(val) {
      val = parseInt(val);
      const freq = 2400 + val;
      const el = document.getElementById('txChEndDisplay');
      if (el) el.innerText = `Canal ${val} (${freq} MHz)`;
    }

    function syncTxHopInterval(val) {
      const el = document.getElementById('txHopIntDisplay');
      if (el) el.innerText = `${val} ms`;
    }

    function syncTxPps(val) {
      const el = document.getElementById('txPpsDisplay');
      if (el) el.innerText = `${val} Paquetes / seg`;
    }

    function updatePayloadCount(val) {
      const el = document.getElementById('txPayloadCount');
      if (el) el.innerText = `${val.length}/32 bytes`;
    }

    function randomizeTxAddress() {
      const hex = '0123456789ABCDEF';
      let addr = '';
      for (let i = 0; i < 10; i++) {
        addr += hex[Math.floor(Math.random() * 16)];
      }
      const el = document.getElementById('txAddress');
      if (el) el.value = addr;
      showToast('Nueva dirección MAC RF generada: ' + addr);
    }

    function applyTxPreset(presetKey) {
      if (presetKey === 'custom') return;

      if (presetKey === 'cw_wifi') {
        selectTxMode(0);
        document.getElementById('txChannelSlider').value = 37;
        syncTxChannel(37);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txAutoStop').value = 30;
      } else if (presetKey === 'cw_ble37') {
        selectTxMode(0);
        document.getElementById('txChannelSlider').value = 2;
        syncTxChannel(2);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txAutoStop').value = 30;
      } else if (presetKey === 'esb_burst') {
        selectTxMode(1);
        document.getElementById('txChannelSlider').value = 37;
        syncTxChannel(37);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txDataRate').value = 0; // 1M
        document.getElementById('txPpsSlider').value = 100;
        syncTxPps(100);
        document.getElementById('txCrcLength').value = 2; // 16-bit
        document.getElementById('txAutoAck').checked = false;
        document.getElementById('txAutoStop').value = 30;
        document.getElementById('txAddress').value = 'E7E7E7E7E7';
        document.getElementById('txPayload').value = 'ESP32_NRF_BURST_TEST';
        updatePayloadCount('ESP32_NRF_BURST_TEST');
      } else if (presetKey === 'esb_longrange') {
        selectTxMode(1);
        document.getElementById('txChannelSlider').value = 80;
        syncTxChannel(80);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txDataRate').value = 2; // 250K
        document.getElementById('txPpsSlider').value = 20;
        syncTxPps(20);
        document.getElementById('txCrcLength').value = 2;
        document.getElementById('txAutoAck').checked = false;
        document.getElementById('txAutoStop').value = 60;
        document.getElementById('txAddress').value = '1122334455';
        document.getElementById('txPayload').value = 'NRF_LONG_RANGE_250K';
        updatePayloadCount('NRF_LONG_RANGE_250K');
      } else if (presetKey === 'hop_wifi') {
        selectTxMode(2);
        document.getElementById('txChannelSlider').value = 12;
        syncTxChannel(12);
        document.getElementById('txChannelEndSlider').value = 62;
        syncTxChannelEnd(62);
        document.getElementById('txHopIntervalSlider').value = 25;
        syncTxHopInterval(25);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txDataRate').value = 0;
        document.getElementById('txPpsSlider').value = 50;
        syncTxPps(50);
        document.getElementById('txAutoStop').value = 30;
        document.getElementById('txPayload').value = 'WIFI_BAND_HOP_PING';
        updatePayloadCount('WIFI_BAND_HOP_PING');
      } else if (presetKey === 'hop_sweep') {
        selectTxMode(2);
        document.getElementById('txChannelSlider').value = 0;
        syncTxChannel(0);
        document.getElementById('txChannelEndSlider').value = 125;
        syncTxChannelEnd(125);
        document.getElementById('txHopIntervalSlider').value = 15;
        syncTxHopInterval(15);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txDataRate').value = 1;
        document.getElementById('txPpsSlider').value = 60;
        syncTxPps(60);
        document.getElementById('txAutoStop').value = 20;
        document.getElementById('txPayload').value = 'FULL_BAND_SWEEP_24G';
        updatePayloadCount('FULL_BAND_SWEEP_24G');
      } else if (presetKey === 'ble_beacon') {
        selectTxMode(3);
        document.getElementById('txChannelSlider').value = 2;
        syncTxChannel(2);
        document.getElementById('txPowerLevel').value = 3;
        document.getElementById('txDataRate').value = 0;
        document.getElementById('txPpsSlider').value = 10;
        syncTxPps(10);
        document.getElementById('txAutoStop').value = 60;
        document.getElementById('txPayload').value = 'ESP32-BEACON';
        updatePayloadCount('ESP32-BEACON');
      }
      showToast('Perfil "' + presetKey + '" aplicado correctamente');
    }

    async function startCustomTransmitter() {
      const mode = parseInt(document.getElementById('txSelectedMode').value);
      const channel = parseInt(document.getElementById('txChannelSlider').value);
      let channelEnd = parseInt(document.getElementById('txChannelEndSlider').value);
      if (mode === 2 && channelEnd < channel) {
        channelEnd = channel;
        document.getElementById('txChannelEndSlider').value = channel;
        syncTxChannelEnd(channel);
      }
      const hopIntervalMs = parseInt(document.getElementById('txHopIntervalSlider').value);
      const powerLevel = parseInt(document.getElementById('txPowerLevel').value);
      const dataRate = parseInt(document.getElementById('txDataRate').value);
      const crcLength = parseInt(document.getElementById('txCrcLength').value);
      const autoAck = document.getElementById('txAutoAck').checked;
      const packetsPerSec = parseInt(document.getElementById('txPpsSlider').value);
      const autoStopSec = parseInt(document.getElementById('txAutoStop').value);
      let payload = document.getElementById('txPayload').value;
      let address = document.getElementById('txAddress').value.replace(/[^0-9A-Fa-f]/g, '').toUpperCase();
      if (address.length < 10) address = address.padEnd(10, '0');

      pauseNrfScanner();

      const payloadBody = {
        mode,
        channel,
        channelEnd,
        hopIntervalMs,
        powerLevel,
        dataRate,
        crcLength,
        autoAck: autoAck ? 1 : 0,
        packetsPerSec,
        autoStopSec,
        payload,
        address
      };

      try {
        const res = await fetch('/api/nrf/transmitter/start', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify(payloadBody)
        });
        const data = await res.json();
        showToast('Emisión RF iniciada: ' + data.modeStr);
        logTxEvent(`[TX] Transmisor activo en Modo ${data.modeStr} | Frecuencia: ${data.currentFreqMhz} MHz | Potencia: +${data.powerDbm} dBm`);
        
        if (!txTelemetryTimer) {
          txTelemetryTimer = setInterval(pollTxStatus, 800);
        }
        pollTxStatus();
      } catch (e) {
        showToast('Error al iniciar transmisión RF');
        logTxEvent('[ERR] Fallo de comunicación con ESP32 al iniciar TX');
      }
    }

    async function stopCustomTransmitter() {
      try {
        const res = await fetch('/api/nrf/transmitter/stop', { method: 'POST' });
        const data = await res.json();
        showToast('Emisión RF detenida');
        logTxEvent('[TX] Transmisión detenida por el operador. Radio en reposo.');
        pollTxStatus();
      } catch (e) {
        showToast('Error al detener transmisión RF');
      }
    }

    async function pollTxStatus() {
      try {
        const res = await fetch('/api/nrf/transmitter/status');
        const data = await res.json();

        const hudStatus = document.getElementById('txHudStatus');
        const hudDot = document.getElementById('txHudDot');
        const hudMode = document.getElementById('txHudMode');
        const hudFreq = document.getElementById('txHudFreq');
        const hudCh = document.getElementById('txHudChannel');
        const hudPow = document.getElementById('txHudPower');
        const hudRate = document.getElementById('txHudRate');
        const hudPkts = document.getElementById('txHudPackets');
        const hudTimer = document.getElementById('txHudTimer');
        const barFill = document.getElementById('txTimerProgressBar');
        const badge = document.getElementById('nrfTxLiveBadge');
        const indicator = document.getElementById('txLiveIndicator');
        const btnStart = document.getElementById('btnNrfStartTx');

        if (data.active) {
          if (hudStatus) {
            hudStatus.innerText = 'TRANSMITIENDO';
            hudStatus.style.color = '#ef4444';
          }
          if (hudDot) {
            hudDot.style.background = '#ef4444';
            hudDot.style.animation = 'pulse 1s infinite';
          }
          if (hudMode) hudMode.innerText = data.modeStr;
          if (hudFreq) hudFreq.innerText = data.currentFreqMhz + ' MHz';
          if (hudCh) hudCh.innerText = 'Canal ' + data.currentChannel + ' (' + data.elapsedSec + 's activo)';
          if (hudPow) hudPow.innerText = '+' + data.powerDbm + ' dBm (100 mW)';
          
          let rateStr = (data.dataRate === 1) ? '2 Mbps' : (data.dataRate === 2) ? '250 Kbps' : '1 Mbps';
          if (hudRate) hudRate.innerText = rateStr + ' • Tasa: ' + (data.ratePps ? data.ratePps.toFixed(1) : '0') + ' PPS';
          if (hudPkts) hudPkts.innerText = (data.packetsSent || 0).toLocaleString() + ' pkts (' + (data.ratePps ? data.ratePps.toFixed(0) : '0') + ' PPS)';
          
          if (data.remainingSec > 0) {
            if (hudTimer) hudTimer.innerText = 'Auto-Stop en ' + data.remainingSec + 's';
            if (barFill) {
              const total = data.elapsedSec + data.remainingSec;
              const pct = Math.min(100, Math.round((data.elapsedSec / total) * 100));
              barFill.style.width = pct + '%';
            }
          } else {
            if (hudTimer) hudTimer.innerText = 'Sin límite de tiempo';
            if (barFill) barFill.style.width = '100%';
          }

          if (badge) badge.style.display = 'inline-block';
          if (indicator) indicator.style.display = 'flex';
          if (btnStart) {
            btnStart.style.background = 'linear-gradient(135deg, #ef4444, #dc2626)';
            document.getElementById('txtNrfStartTx').innerText = 'Reiniciar Transmisión RF';
          }
        } else {
          if (hudStatus) {
            hudStatus.innerText = 'EN REPOSO';
            hudStatus.style.color = '#9ca3af';
          }
          if (hudDot) {
            hudDot.style.background = '#9ca3af';
            hudDot.style.animation = 'none';
          }
          if (hudMode) hudMode.innerText = 'Sin transmisión activa';
          if (hudTimer) hudTimer.innerText = 'Corte térmico: Inactivo';
          if (barFill) barFill.style.width = '0%';
          if (badge) badge.style.display = 'none';
          if (indicator) indicator.style.display = 'none';
          if (btnStart) {
            btnStart.style.background = 'linear-gradient(135deg, #ea580c, #f97316)';
            document.getElementById('txtNrfStartTx').innerText = 'Iniciar Emisión RF Custom';
          }
        }

        checkNrfStatus();
      } catch (e) {
        // Silencio en poll
      }
    }

    function logTxEvent(msg) {
      const log = document.getElementById('txConsoleLog');
      if (log) {
        const d = new Date();
        const time = d.toTimeString().split(' ')[0] + '.' + String(d.getMilliseconds()).padStart(3, '0');
        log.innerHTML = `<div>[${time}] ${msg}</div>` + log.innerHTML;
      }
    }

    function clearTxConsole() {
      const log = document.getElementById('txConsoleLog');
      if (log) log.innerHTML = '<div>[SYS] Consola de telemetría limpia.</div>';
    }

    async function startNrfCarrier() {
      const channel = document.getElementById('nrfCarrierChannel') ? document.getElementById('nrfCarrierChannel').value : 37;
      const power = document.getElementById('nrfCarrierPower') ? document.getElementById('nrfCarrierPower').value : 3;
      
      try {
        const res = await fetch('/api/nrf/carrier/start', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ channel: parseInt(channel), power: parseInt(power) })
        });
        const data = await res.json();
        showToast('Portadora RF activa en canal ' + channel);
        logNrfEvent(`Portadora continua iniciada en Canal ${channel} (${2400 + parseInt(channel)} MHz) | Potencia Nivel ${power}`);
        checkNrfStatus();
      } catch (e) {
        showToast('Error al iniciar portadora');
      }
    }

    async function stopNrfCarrier() {
      try {
        const res = await fetch('/api/nrf/carrier/stop', { method: 'POST' });
        const data = await res.json();
        showToast('Portadora RF detenida');
        logNrfEvent('Portadora continua detenida. Radio en reposo.');
        checkNrfStatus();
      } catch (e) {
        showToast('Error al detener portadora');
      }
    }

    function logNrfEvent(msg) {
      const log = document.getElementById('nrfConsoleLog');
      if (log) {
        const d = new Date();
        const time = d.toTimeString().split(' ')[0];
        log.innerHTML = `<div>[${time}] ${msg}</div>` + log.innerHTML;
      }
    }
  </script>
</body>
</html>
)rawliteral";

#endif // UI_DASHBOARD_H
