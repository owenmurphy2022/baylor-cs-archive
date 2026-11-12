package edu.baylor.ecs.csi3471;


import javax.swing.*;
import java.awt.*;

public class ComboBox {

    // methods should be in the form:
    // public static JComboBox getAnimalComboBox();
    static JComboBox animalBox;

    public static JComboBox getAnimalComboBox() {


        animalBox = new JComboBox();

        return animalBox;
    }

    public static JComboBox getCombo2() {

        String []patternExamples = {"oh", "my", "gosh"};

        JComboBox patternList = new JComboBox(patternExamples);
        patternList.setEditable(true);

        return patternList;
    }

    public static void updateAnimalComboBox() {
        Table.animalSet.forEach(x -> {
            if (((DefaultComboBoxModel)animalBox.getModel()).getIndexOf(x) < 0) {
                System.out.println(x.getAnimal());
                animalBox.addItem(x.getAnimal());
            }
        });
    }





    public static JPanel getComboBoxPanel () {

        JPanel comboBoxPanel = new JPanel();
        comboBoxPanel.setLayout(new BoxLayout(comboBoxPanel, BoxLayout.X_AXIS));

        comboBoxPanel.add(getAnimalComboBox());

        comboBoxPanel.add(getCombo2());

        return comboBoxPanel;
    }

}
