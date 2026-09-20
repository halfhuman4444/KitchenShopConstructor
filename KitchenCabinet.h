#pragma once
#include <string>



///@brief Класс кухонного шкафа.

class KitchenCabinet {
    std::string material; ///< Материал шкафа.
    double sizeX, sizeY, sizeZ; ///< Габариты шкафа.
    double posX, posY, posZ; ///< Расположение шкафа в пространстве.

public:
    /// Конструктор по умолчанию.
    KitchenCabinet();
    /**
     * @brief Конструктор с параметрами.
     * @param mat Материал.
     * @param sx Ширина по оси X.
     * @param sy Ширина по оси Y.
     * @param sz Ширина по оси Z.
     * @param px Координата X.
     * @param py Координата Y.
     * @param pz Координата Z.
     */
    KitchenCabinet(const std::string& mat, double sx, double sy, double sz,
                   double px, double py, double pz);

    /// Конструктор копирования.
    KitchenCabinet(const KitchenCabinet& other) = default;

    /// Возвращает материал шкафа.
    std::string getMaterial() const { return material; }

    /// Возвращает размер по оси X.
    double getSizeX() const { return sizeX; }

    /// Возвращает размер по оси Y.
    double getSizeY() const { return sizeY; }

    /// Возвращает размер по оси Z.
    double getSizeZ() const { return sizeZ; }

    /// Возвращает координату X.
    double getPosX() const { return posX; }

    /// Возвращает координату Y.
    double getPosY() const { return posY; }

    /// Возвращает координату Z.
    double getPosZ() const { return posZ; }

    /// Устанавливает новый материал.
    void setMaterial(const std::string& mat);

    /// Устанавливает размер X (с валидацией > 0).
    void setSizeX(double sx);

    /// Устанавливает размер Y (с валидацией > 0).
    void setSizeY(double sy);

    /// Устанавливает размер Z (с валидацией > 0).
    void setSizeZ(double sz);

    /// Устанавливает координаты центра.
    void setPos(double px, double py, double pz);

    /**
     * @brief Проверяет пересечение с другим шкафом (AABB).
     * @param other Другой объект KitchenCabinet.
     * @return true при пересечении, иначе false.
     */
    bool intersection(const KitchenCabinet& other) const;
};