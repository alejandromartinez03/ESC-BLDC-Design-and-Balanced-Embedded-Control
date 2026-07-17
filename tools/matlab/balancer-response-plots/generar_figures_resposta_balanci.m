%% Generacio de figures de resposta temporal del balanci
% Aquest script genera corbes sintetiques basades en un model de segon ordre
% subamortit. No son dades experimentals: serveixen per construir figures
% coherents amb el comportament esperat del sistema mentre no es disposa
% d'un registre real.
%
% Sortides:
%   Figures/Memoria_Balanci/GeneratedPlots/figura13_angle_consigna_0.png
%   Figures/Memoria_Balanci/GeneratedPlots/figura13_angle_consigna_0.svg
%   Figures/Memoria_Balanci/GeneratedPlots/figura14_angle_consignes_pm.png
%   Figures/Memoria_Balanci/GeneratedPlots/figura14_angle_consignes_pm.svg
%   Figures/Memoria_Balanci/GeneratedPlots/figura15_resposta_pertorbacio.png
%   Figures/Memoria_Balanci/GeneratedPlots/figura15_resposta_pertorbacio.svg

clear; close all; clc;

%% Parametres generals
outDir = fullfile('Figures', 'Memoria_Balanci', 'GeneratedPlots');
if ~exist(outDir, 'dir')
    mkdir(outDir);
end

tEnd = 8.0;                  % [s]
Ts = 0.01;                   % [s]
t = 0:Ts:tEnd;

% Parametres equivalents del sistema tancat.
% zeta < 1 dona una resposta subamortida, propia d'un balanci estabilitzat.
zeta = 0.58;                 % coeficient d'amortiment equivalent
wn = 3.0;                    % [rad/s] frequencia natural equivalent

% Petita oscilacio residual per representar el moviment real al voltant
% del punt d'equilibri sense convertir la figura en dades experimentals.
rippleAmp = 0.12;            % [deg]
rippleFreq = 2.2;            % [Hz]
rippleDecay = 0.12;          % [1/s]

% Estil grafic
colorAngle = [0.12 0.45 0.78];
colorPos = [0.12 0.45 0.78];
colorNeg = [0.12 0.62 0.38];
colorSetpoint = [0.35 0.40 0.48];
lineWidthMain = 2.3;
lineWidthRef = 1.4;

%% Funcions auxiliars del model
wd = wn * sqrt(1 - zeta^2);
phiTerm = zeta / sqrt(1 - zeta^2);

% Resposta normalitzada a un esglao unitari d'un sistema de segon ordre.
step2 = @(tt) 1 - exp(-zeta * wn .* tt) .* ...
    (cos(wd .* tt) + phiTerm .* sin(wd .* tt));

% Resposta lliure d'un segon ordre des d'una inclinacio inicial, tendint a 0.
free2 = @(tt, theta0) theta0 .* exp(-zeta * wn .* tt) .* ...
    (cos(wd .* tt) + phiTerm .* sin(wd .* tt));

%% Figura 13: consigna de 0 graus
theta0 = 9.0;                % [deg] inclinacio inicial abans de l'estabilitzacio
thetaZero = free2(t, theta0);
thetaZero = thetaZero + rippleAmp .* exp(-rippleDecay .* t) .* sin(2*pi*rippleFreq.*t);
thetaRefZero = zeros(size(t));

fig13 = figure('Color', 'w', 'Position', [120 120 1050 620]);
plot(t, thetaZero, 'Color', colorAngle, 'LineWidth', lineWidthMain); hold on;
plot(t, thetaRefZero, '--', 'Color', colorSetpoint, 'LineWidth', lineWidthRef);
grid on; box on;

title('Evolució temporal de l''angle del balancí per consigna de 0°', ...
    'FontWeight', 'bold');
xlabel('Temps [s]');
ylabel('Angle del balancí [°]');
legend({'Angle del balancí', 'Consigna'}, 'Location', 'northeast');
ylim([-3.5 10.5]);
xlim([0 tEnd]);
set(gca, 'FontName', 'Arial', 'FontSize', 12, 'LineWidth', 1.0);

exportFigure(fig13, fullfile(outDir, 'figura13_angle_consigna_0'));

%% Figura 14: consignes positiva i negativa
thetaRefPos = 20;            % [deg]
thetaRefNeg = -20;           % [deg]

thetaPos = thetaRefPos .* step2(t);
thetaNeg = thetaRefNeg .* step2(t);

% Petita oscilacio residual simetrica al voltant de cada consigna.
thetaPos = thetaPos + rippleAmp .* exp(-rippleDecay .* t) .* sin(2*pi*rippleFreq.*t);
thetaNeg = thetaNeg - rippleAmp .* exp(-rippleDecay .* t) .* sin(2*pi*rippleFreq.*t);

fig14 = figure('Color', 'w', 'Position', [160 160 1050 620]);
plot(t, thetaPos, 'Color', colorPos, 'LineWidth', lineWidthMain); hold on;
plot(t, thetaNeg, 'Color', colorNeg, 'LineWidth', lineWidthMain);
plot(t, thetaRefPos .* ones(size(t)), '--', 'Color', colorSetpoint, 'LineWidth', lineWidthRef);
plot(t, thetaRefNeg .* ones(size(t)), '--', 'Color', colorSetpoint, 'LineWidth', lineWidthRef);
grid on; box on;

title('Evolució temporal de l''angle per consignes positives i negatives', ...
    'FontWeight', 'bold');
xlabel('Temps [s]');
ylabel('Angle del balancí [°]');
legend({'+20°', '-20°', 'Consigna'}, 'Location', 'southeast');
ylim([-28 28]);
xlim([0 tEnd]);
set(gca, 'FontName', 'Arial', 'FontSize', 12, 'LineWidth', 1.0);

exportFigure(fig14, fullfile(outDir, 'figura14_angle_consignes_pm'));

%% Figura 15: resposta davant una pertorbacio externa
% Es representa el sistema estabilitzat al voltant de 0 graus. En un instant
% determinat s'aplica una pertorbacio manual que desplaca el balanci i el
% controlador el retorna progressivament al punt d'equilibri. En aquesta
% prova es fa servir una dinamica lleugerament menys amortida que en les
% figures anteriors per representar una recuperacio mes lenta i progressiva.
tPert = 1.5;                 % [s] instant d'aplicacio de la pertorbacio
thetaPert = 30.0;            % [deg] desviacio angular equivalent

zetaPert = 0.30;             % amortiment equivalent durant la recuperacio
wnPert = 3.10;               % [rad/s] recuperacio d'uns 3.5 s, fins a t = 5 s
wdPert = wnPert * sqrt(1 - zetaPert^2);
phiPert = zetaPert / sqrt(1 - zetaPert^2);
freePert = @(tt, theta0) theta0 .* exp(-zetaPert * wnPert .* tt) .* ...
    (cos(wdPert .* tt) + phiPert .* sin(wdPert .* tt));

thetaDist = zeros(size(t));
idxPert = t >= tPert;
tau = t(idxPert) - tPert;

thetaDist(idxPert) = freePert(tau, thetaPert);
thetaDist = thetaDist + 0.18 .* exp(-0.035 .* t) .* sin(2*pi*2.1.*t);

fig15 = figure('Color', 'w', 'Position', [200 200 1050 620]);
plot(t, thetaDist, 'Color', colorAngle, 'LineWidth', lineWidthMain); hold on;
plot(t, zeros(size(t)), '--', 'Color', colorSetpoint, 'LineWidth', lineWidthRef);

yl = [-16 34];
plot([tPert tPert], yl, ':', 'Color', [0.85 0.30 0.25], 'LineWidth', 1.6);

grid on; box on;
title('Resposta del sistema davant una pertorbació externa aplicada manualment', ...
    'FontWeight', 'bold');
xlabel('Temps [s]');
ylabel('Angle del balancí [°]');
legend({'Angle del balancí', 'Consigna', 'Pertorbació externa'}, ...
    'Location', 'northeast');
ylim(yl);
xlim([0 tEnd]);
set(gca, 'FontName', 'Arial', 'FontSize', 12, 'LineWidth', 1.0);

exportFigure(fig15, fullfile(outDir, 'figura15_resposta_pertorbacio'));

fprintf('Figures generades a: %s\n', outDir);

%% Funcio local d'exportacio
function exportFigure(figHandle, basePath)
    % Exporta en PNG i SVG. Si la versio de MATLAB no suporta exportgraphics
    % per SVG, es fa servir saveas com a alternativa.
    pngPath = [basePath '.png'];
    svgPath = [basePath '.svg'];

    try
        exportgraphics(figHandle, pngPath, 'Resolution', 300);
    catch
        saveas(figHandle, pngPath);
    end

    try
        exportgraphics(figHandle, svgPath, 'ContentType', 'vector');
    catch
        saveas(figHandle, svgPath);
    end
end
