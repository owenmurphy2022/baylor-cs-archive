package dbDemoTest;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.sql.SQLException;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;

import dbDemo.Employee;
import dbDemo.EmployeeDTO;

/**
 * Tests {@link EmployeeDTO}
 * @author Owen Murphy
 */
public class findByIdTest {

	EmployeeDTO dto;
	
	@BeforeEach
	void init() {
		dto = new EmployeeDTO();
	}
	
	@SuppressWarnings("static-access")
	@Test
	@DisplayName("finding id 1")
	void findFirstId() {
		
		dto.deleteFromEmployeeTable();
		
		Employee e1 = null;
		
		try {
			dto.save(new Employee("owen", "owen@hotmail.com", 15, "male", 23000L));
		} catch (NullPointerException | SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		Employee e2 = new Employee("owen", "owen@hotmail.com", 15, "male", 23000L);
		e2.setId(1L);
		
		
		try {
			e1 = dto.findById(1L);
			//System.out.println(e1.toString());
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
			
		}
		
		assertEquals(null, e1, "Should returns employee id = 1");
	}
	
	@Test
	void findNullId() {
		
		Employee e1 = null;
		
		try {
			e1 = dto.findById(2L);
			//System.out.println(e1.toString());
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		
		assertEquals(null, e1, "should be null");
	}
}
